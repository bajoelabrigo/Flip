#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/opt.h>
}

namespace drift {

// FFmpeg's own AAC encoder searches with "twoloop" unless told otherwise, and that one now and then puts a full-scale
// click into quiet, ringing sounds (0.42: a peak of .98 in a track that never passed .75). "fast" does not. Call before
// avcodec_open2; other encoders have no such option and are left as they are.
inline void useSteadyAac(AVCodecContext *ctx)
{
    if (ctx && ctx->codec_id == AV_CODEC_ID_AAC && ctx->priv_data)
        av_opt_set(ctx->priv_data, "aac_coder", "fast", 0);
}

} // namespace drift
