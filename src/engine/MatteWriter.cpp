#include "MatteWriter.h"

#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QUuid>

#include <algorithm>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/error.h>
#include <libavutil/imgutils.h>
#include <libavutil/opt.h>
#include <libswscale/swscale.h>
}

namespace drift {

struct MatteWriter::Impl
{
    AVFormatContext *fmt = nullptr;
    AVCodecContext *ctx = nullptr;
    AVStream *stream = nullptr;
    AVFrame *frame = nullptr;
    AVPacket *pkt = nullptr;

    QString path;
    QString tmpPath;
    QSize size;
    MatteWriter::Mode mode = MatteWriter::Mode::Coverage;
    SwsContext *sws = nullptr; // Colour and Video: RGB888 -> YUV420P
    int64_t nextPts = 0;
    bool headerWritten = false;
    bool finished = false;

    bool drainPackets(QString *errorOut);
    void teardown();
};

bool MatteWriter::Impl::drainPackets(QString *errorOut)
{
    for (;;) {
        const int rc = avcodec_receive_packet(ctx, pkt);
        if (rc == AVERROR(EAGAIN) || rc == AVERROR_EOF)
            return true;
        if (rc < 0) {
            if (errorOut)
                *errorOut = QStringLiteral("Failed to read an encoded matte packet");
            return false;
        }
        av_packet_rescale_ts(pkt, ctx->time_base, stream->time_base);
        pkt->stream_index = stream->index;
        const int wrc = av_interleaved_write_frame(fmt, pkt);
        av_packet_unref(pkt);
        if (wrc < 0) {
            if (errorOut)
                *errorOut = QStringLiteral("Failed to write a matte packet");
            return false;
        }
    }
}

void MatteWriter::Impl::teardown()
{
    if (sws) {
        sws_freeContext(sws);
        sws = nullptr;
    }
    if (frame)
        av_frame_free(&frame);
    if (pkt)
        av_packet_free(&pkt);
    if (ctx)
        avcodec_free_context(&ctx);
    if (fmt) {
        if (fmt->pb && !(fmt->oformat->flags & AVFMT_NOFILE))
            avio_closep(&fmt->pb);
        avformat_free_context(fmt);
        fmt = nullptr;
    }
    stream = nullptr;
}

MatteWriter::MatteWriter()
    : d(std::make_unique<Impl>())
{
}

MatteWriter::~MatteWriter()
{
    abort();
}

bool MatteWriter::open(const QString &path, const QSize &size, int fpsNum, int fpsDen,
                       QString *errorOut, Mode mode)
{
    auto fail = [&](const QString &message) {
        if (errorOut)
            *errorOut = message;
        d->teardown();
        return false;
    };

    if (size.isEmpty() || fpsNum <= 0 || fpsDen <= 0)
        return fail(QStringLiteral("Invalid matte dimensions or frame rate"));

    d->path = path;
    d->mode = mode;
    // Same temp-then-rename discipline as Exporter: a cancelled run must not leave a file that
    // looks like a usable matte.
    d->tmpPath = path + QStringLiteral(".part");
    // H.264 4:2:0 only takes even sizes, and a photo is often odd on one side (an 867-pixel-wide
    // still made the encoder refuse to open). writeFrame stretches each frame to this size, and a
    // matte is laid over the clip's whole frame anyway, so the extra pixel never shows.
    d->size = QSize((size.width() + 1) & ~1, (size.height() + 1) & ~1);
    if (QFile::exists(d->tmpPath))
        QFile::remove(d->tmpPath);

    const QByteArray tmpUtf8 = d->tmpPath.toUtf8();
    avformat_alloc_output_context2(&d->fmt, nullptr, mode == Mode::Alpha ? "webm" : "mp4", tmpUtf8.constData());
    if (!d->fmt)
        return fail(QStringLiteral("Could not create the matte container"));

    const bool alpha = mode == Mode::Alpha;
    const bool video = mode == Mode::Video || alpha;
    const AVCodec *codec = alpha ? avcodec_find_encoder_by_name("libvpx-vp9") : avcodec_find_encoder(AV_CODEC_ID_H264);
    if (!codec)
        return fail(alpha ? QStringLiteral("VP9 encoder not available") : QStringLiteral("H.264 encoder not available"));

    d->stream = avformat_new_stream(d->fmt, nullptr);
    if (!d->stream)
        return fail(QStringLiteral("Could not create the matte stream"));

    d->ctx = avcodec_alloc_context3(codec);
    if (!d->ctx)
        return fail(QStringLiteral("Could not allocate the matte encoder"));

    d->ctx->width = d->size.width();
    d->ctx->height = d->size.height();
    d->ctx->pix_fmt = alpha ? AV_PIX_FMT_YUVA420P : AV_PIX_FMT_YUV420P;
    d->ctx->time_base = AVRational{fpsDen, fpsNum};
    d->ctx->framerate = AVRational{fpsNum, fpsDen};
    // Full range, and not optional. Left unset the stream is tagged limited-range and ClipReader
    // expands 16..235 back out to 0..255 on the way in, which shifts every midtone by about 7% and
    // crushes both ends. A binary SAM2 mask survives that because 0 and 255 clamp back to
    // themselves; a soft RVM alpha does not, and neither does a colour foreground.
    const AVColorRange range = video ? AVCOL_RANGE_MPEG : AVCOL_RANGE_JPEG;
    d->ctx->color_range = range;
    if (video) {
        d->ctx->colorspace = AVCOL_SPC_BT709;
        d->ctx->color_primaries = AVCOL_PRI_BT709;
        d->ctx->color_trc = AVCOL_TRC_BT709;
    }
    // Every frame a keyframe: the compositor seeks to arbitrary times, and a matte that has to
    // decode a GOP to answer costs far more than the size it saves.
    // (A video is played, not sampled at random: with every frame a key, 7 s took 107 MB.)
    d->ctx->gop_size = video ? std::max(1, fpsNum / (fpsDen * 2)) : 1;
    d->ctx->max_b_frames = 0;
    if (d->fmt->oformat->flags & AVFMT_GLOBALHEADER)
        d->ctx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    if (mode == Mode::Coverage) {
        av_opt_set(d->ctx->priv_data, "qp", "0", 0); // lossless luma: the mask edge is the payload
    } else if (mode == Mode::Video) {
        av_opt_set(d->ctx->priv_data, "crf", "21", 0);
    } else if (alpha) {
        d->ctx->bit_rate = 0;
        d->ctx->thread_count = 0;
        av_opt_set(d->ctx->priv_data, "crf", "20", 0);
        av_opt_set(d->ctx->priv_data, "deadline", "good", 0);
        av_opt_set(d->ctx->priv_data, "cpu-used", "5", 0);
        av_opt_set(d->ctx->priv_data, "row-mt", "1", 0);
        // VP9 with an alpha plane cannot use alternate-reference frames.
        av_opt_set(d->ctx->priv_data, "auto-alt-ref", "0", 0);
        av_opt_set(d->ctx->priv_data, "lag-in-frames", "0", 0);
    } else {
        // Ordinary picture content. Lossless would run to hundreds of megabytes for a clip and buy
        // nothing: this is only ever sampled where the alpha is already non-zero.
        av_opt_set(d->ctx->priv_data, "crf", "16", 0);
    }
    if (!alpha) {
        av_opt_set(d->ctx->priv_data, "preset", "veryfast", 0);
        av_opt_set(d->ctx->priv_data, "tune", "fastdecode", 0);
    }

    if (avcodec_open2(d->ctx, codec, nullptr) < 0)
        return fail(QStringLiteral("Could not open the matte encoder"));

    avcodec_parameters_from_context(d->stream->codecpar, d->ctx);
    d->stream->time_base = d->ctx->time_base;
    // Without this the muxer infers the rate from packet timestamps and lands on 29.97 for a
    // 30 fps matte, which slides the mask off the subject further into the clip.
    d->stream->avg_frame_rate = AVRational{fpsNum, fpsDen};
    d->stream->r_frame_rate = AVRational{fpsNum, fpsDen};
    // How a reader learns, before decoding anything, that there is transparency inside.
    if (alpha)
        av_dict_set(&d->stream->metadata, "alpha_mode", "1", 0);

    if (!(d->fmt->oformat->flags & AVFMT_NOFILE)) {
        const int rc = avio_open(&d->fmt->pb, tmpUtf8.constData(), AVIO_FLAG_WRITE);
        if (rc < 0) {
            // The path and the code, not just "could not open": this is the one step that depends
            // on where the sidecar lands, and a bare failure says nothing about which of the two
            // (path or permission) was wrong.
            char reason[AV_ERROR_MAX_STRING_SIZE] = {0};
            av_strerror(rc, reason, sizeof(reason));
            return fail(QStringLiteral("Could not open the matte file for writing: %1 (%2, error %3)")
                            .arg(d->tmpPath, QString::fromUtf8(reason))
                            .arg(rc));
        }
    }

    if (avformat_write_header(d->fmt, nullptr) < 0)
        return fail(QStringLiteral("Could not write the matte header"));
    d->headerWritten = true;

    d->pkt = av_packet_alloc();
    d->frame = av_frame_alloc();
    if (!d->pkt || !d->frame)
        return fail(QStringLiteral("Could not allocate matte frame buffers"));

    d->frame->format = d->ctx->pix_fmt;
    d->frame->width = d->size.width();
    d->frame->height = d->size.height();
    d->frame->color_range = range;
    if (av_frame_get_buffer(d->frame, 0) < 0)
        return fail(QStringLiteral("Could not allocate the matte frame"));

    if (mode != Mode::Coverage) {
        d->sws = sws_getContext(d->size.width(), d->size.height(), alpha ? AV_PIX_FMT_RGBA : AV_PIX_FMT_RGB24, d->size.width(),
                                d->size.height(), d->ctx->pix_fmt, SWS_BILINEAR, nullptr, nullptr,
                                nullptr);
        if (!d->sws)
            return fail(QStringLiteral("Could not create the matte colour converter"));
        // Match the range tagged above, or swscale writes limited-range luma into a stream
        // that says otherwise.
        const int *coeff = sws_getCoefficients(SWS_CS_ITU709);
        sws_setColorspaceDetails(d->sws, coeff, 1, coeff, video ? 0 : 1, 0, 1 << 16, 1 << 16);
    }

    return true;
}

namespace {
// Where nothing was drawn a picture is black under its transparency, and 4:2:0 mixes that black into the
// edges: a dark thread around every letter. The colour of the nearest drawn pixels goes there instead.
void bleedColour(QImage &image)
{
    const QSize small(std::max(1, image.width() / 8), std::max(1, image.height() / 8));
    const QImage near = image.convertToFormat(QImage::Format_RGBA8888_Premultiplied)
                            .scaled(small, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                            .convertToFormat(QImage::Format_RGBA8888);
    for (int y = 0; y < image.height(); ++y) {
        uchar *line = image.scanLine(y);
        const uchar *from = near.constScanLine(std::min(y / 8, small.height() - 1));
        for (int x = 0; x < image.width(); ++x, line += 4) {
            if (line[3] > 0)
                continue;
            const uchar *c = from + 4 * std::min(x / 8, small.width() - 1);
            line[0] = c[0];
            line[1] = c[1];
            line[2] = c[2];
        }
    }
}
} // namespace

bool MatteWriter::writeFrame(const QImage &image, QString *errorOut)
{
    if (!d->ctx || !d->frame) {
        if (errorOut)
            *errorOut = QStringLiteral("Matte writer is not open");
        return false;
    }

    const QImage::Format want =
        d->mode == Mode::Coverage ? QImage::Format_Grayscale8
        : d->mode == Mode::Alpha  ? QImage::Format_RGBA8888
                                  : QImage::Format_RGB888;
    QImage src = image.format() == want ? image : image.convertToFormat(want);
    if (src.size() != d->size)
        src = src.scaled(d->size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    if (av_frame_make_writable(d->frame) < 0) {
        if (errorOut)
            *errorOut = QStringLiteral("Could not make the matte frame writable");
        return false;
    }

    if (d->mode == Mode::Coverage) {
        // Mask into luma; chroma stays neutral and is never read back.
        for (int y = 0; y < d->size.height(); ++y) {
            memcpy(d->frame->data[0] + y * d->frame->linesize[0], src.constScanLine(y),
                   size_t(d->size.width()));
        }
        for (int p = 1; p <= 2; ++p) {
            for (int y = 0; y < (d->size.height() + 1) / 2; ++y)
                memset(d->frame->data[p] + y * d->frame->linesize[p], 128,
                       size_t((d->size.width() + 1) / 2));
        }
    } else {
        if (d->mode == Mode::Alpha)
            bleedColour(src);
        const uint8_t *planes[1] = {src.constBits()};
        const int strides[1] = {int(src.bytesPerLine())};
        sws_scale(d->sws, planes, strides, 0, d->size.height(), d->frame->data,
                  d->frame->linesize);
    }
    d->frame->pts = d->nextPts++;
    d->frame->duration = 1; // one tick of the encoder time base

    if (avcodec_send_frame(d->ctx, d->frame) < 0) {
        if (errorOut)
            *errorOut = QStringLiteral("Matte encoder rejected a frame");
        return false;
    }
    return d->drainPackets(errorOut);
}

bool MatteWriter::finish(QString *errorOut)
{
    if (d->finished)
        return true;
    if (!d->ctx || !d->fmt) {
        if (errorOut)
            *errorOut = QStringLiteral("Matte writer is not open");
        return false;
    }

    if (avcodec_send_frame(d->ctx, nullptr) < 0) {
        if (errorOut)
            *errorOut = QStringLiteral("Could not flush the matte encoder");
        return false;
    }
    if (!d->drainPackets(errorOut))
        return false;
    if (av_write_trailer(d->fmt) < 0) {
        if (errorOut)
            *errorOut = QStringLiteral("Could not write the matte trailer");
        return false;
    }

    d->teardown();

    if (QFile::exists(d->path))
        QFile::remove(d->path);
    if (!QFile::rename(d->tmpPath, d->path)) {
        if (errorOut)
            *errorOut = QStringLiteral("Could not move the matte into place");
        return false;
    }

    d->finished = true;
    return true;
}

void MatteWriter::abort()
{
    if (d->finished)
        return;
    d->teardown();
    if (!d->tmpPath.isEmpty() && QFile::exists(d->tmpPath))
        QFile::remove(d->tmpPath);
    d->tmpPath.clear();
}

QString matteCacheDir()
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (base.isEmpty())
        return {};
    const QString dir = QDir(base).filePath(QStringLiteral("mattes"));
    QDir().mkpath(dir);
    return dir;
}

QString newMattePath()
{
    const QString dir = matteCacheDir();
    if (dir.isEmpty())
        return {};
    const QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    return QDir(dir).filePath(id + QStringLiteral(".mp4"));
}

} // namespace drift
