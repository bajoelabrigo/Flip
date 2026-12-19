#include <QtTest>

#include <cstring>
#include <functional>

#include <QFontDatabase>
#include <QPainter>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QOpenGLExtraFunctions>

#include "core/Project.h"
#include "engine/FrameCompositor.h"
#include "engine/GlRuntime.h"
#include "engine/GpuCompositor.h"
#include "engine/GpuEffectExecutor.h"
#include "engine/EmojiCatalog.h"
#include "engine/FontCatalog.h"
#include "engine/SkiaRuntime.h"
#include "engine/SkiaShapePainter.h"
#include "engine/SkiaTextGeometry.h"
#include "engine/SkiaTextPainter.h"
#include "engine/SkiaTextEffects.h"
#include "engine/TextLayout.h"
#include "core/TextAnimationPreset.h"
#include "core/TextLook.h"
#include "engine/VectorPainter.h"

#include "include/core/SkBlurTypes.h"
#include "include/core/SkCanvas.h"
#include "include/core/SkColor.h"
#include "include/core/SkContourMeasure.h"
#include "include/core/SkM44.h"
#include "include/core/SkMaskFilter.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPathBuilder.h"
#include "include/core/SkPathEffect.h"
#include "include/core/SkRect.h"
#include "include/core/SkShader.h"
#include "include/core/SkString.h"
#include "include/effects/SkGradient.h"
#include "include/effects/SkRuntimeEffect.h"
#include "include/effects/SkShaderMaskFilter.h"
#include "include/effects/SkTrimPathEffect.h"

using namespace drift;

Q_DECLARE_METATYPE(drift::TextStyle)

// fonts/ is addon content (gitignored; tests.yml stages it from Drift-Addons). A packaging
// build such as the Arch PKGBUILD's check() has none, and then "Inter" resolves to whatever Qt
// falls back to — placeholder boxes in a font-less container — which is not what these tests
// measure. Same guard as tst_engine.
#define SKIP_WITHOUT_FONTS()                                                                        \
    do {                                                                                            \
        if (fontCatalog().isEmpty())                                                                \
            QSKIP("font bundle not present — see recipes/fetch-fonts.py in drift-addons");          \
    } while (false)

namespace {

// An opaque red square at (10,10)-(30,30) and a half-transparent red one at (40,10)-(60,30).
// Straight-alpha readback must give (255,0,0,128) for the second, not the premultiplied
// (128,0,0,128) Skia produces.
class TwoSquares : public skia::VectorPainter
{
public:
    explicit TwoSquares(quint64 key = 0) : m_key(key) {}
    QSize size() const override { return QSize(80, 40); }
    quint64 cacheKey() const override { return m_key; }
    void paint(SkCanvas &canvas) const override
    {
        SkPaint opaque;
        opaque.setColor(SK_ColorRED);
        canvas.drawRect(SkRect::MakeXYWH(10, 10, 20, 20), opaque);
        SkPaint half;
        half.setColor(SkColorSetARGB(128, 255, 0, 0));
        canvas.drawRect(SkRect::MakeXYWH(40, 10, 20, 20), half);
    }

private:
    quint64 m_key;
};


// Every Skia primitive the text rework leans on, drawn side by side on one 320x80 canvas so the
// CPU and Ganesh paths can be checked with the same pixel probes:
//   A (10..70)   SkSL runtime shader over a child shader
//   B (90..150)  shader mask filter: a horizontal alpha ramp
//   C (170..230) stroked line trimmed to its first half
//   D (260..300) outer-blur mask filter (hollow inside, halo outside)
//   E (10..70, rows 2..12) OKLab-interpolated gradient
//   F (90..150, rows 62..78) saveLayer whose paint carries a mask filter (probe only)
class PrimitiveProbe : public skia::VectorPainter
{
public:
    QSize size() const override { return QSize(320, 80); }
    quint64 cacheKey() const override { return 0; }
    void paint(SkCanvas &canvas) const override
    {
        static const char kSksl[] =
            "uniform half4 uColor; uniform shader base;"
            "half4 main(float2 p) { return base.eval(p) * uColor; }";
        const SkRuntimeEffect::Result effect = SkRuntimeEffect::MakeForShader(SkString(kSksl));
        if (effect.effect) {
            SkRuntimeEffectBuilder builder(effect.effect);
            builder.uniform("uColor") = SkV4{0.0f, 1.0f, 0.0f, 1.0f};
            builder.child("base") = SkShaders::Color(SK_ColorWHITE);
            SkPaint p;
            p.setShader(builder.makeShader());
            canvas.drawRect(SkRect::MakeXYWH(10, 20, 60, 40), p);
        }

        const SkPoint rampPts[2] = {{90, 0}, {150, 0}};
        const SkColor4f rampColors[2] = {SkColors::kWhite, SkColors::kTransparent};
        const float rampPos[2] = {0.0f, 1.0f};
        const SkGradient::Colors rampStops{SkSpan<const SkColor4f>(rampColors, 2),
                                           SkSpan<const float>(rampPos, 2), SkTileMode::kClamp};
        const SkGradient ramp{rampStops, SkGradient::Interpolation{}};
        {
            SkPaint p;
            p.setColor(SK_ColorRED);
            p.setMaskFilter(SkShaderMaskFilter::Make(SkShaders::LinearGradient(rampPts, ramp)));
            canvas.drawRect(SkRect::MakeXYWH(90, 20, 60, 40), p);
        }
        {
            SkPathBuilder pb;
            pb.moveTo(170, 40);
            pb.lineTo(230, 40);
            SkPaint p;
            p.setColor(SK_ColorBLUE);
            p.setStyle(SkPaint::kStroke_Style);
            p.setStrokeWidth(8);
            p.setPathEffect(SkTrimPathEffect::Make(0.0f, 0.5f));
            canvas.drawPath(pb.detach(), p);
        }
        {
            SkPaint p;
            p.setColor(SK_ColorWHITE);
            p.setMaskFilter(SkMaskFilter::MakeBlur(kOuter_SkBlurStyle, 4.0f));
            canvas.drawRect(SkRect::MakeXYWH(260, 25, 40, 30), p);
        }
        {
            const SkPoint pts[2] = {{10, 0}, {70, 0}};
            const SkColor4f colors[2] = {SkColors::kRed, SkColors::kBlue};
            const SkGradient::Colors stops{SkSpan<const SkColor4f>(colors, 2), SkSpan<const float>(rampPos, 2),
                                           SkTileMode::kClamp};
            SkGradient::Interpolation interp;
            interp.fColorSpace = SkGradient::Interpolation::ColorSpace::kOKLab;
            const SkGradient grad{stops, interp};
            SkPaint p;
            p.setShader(SkShaders::LinearGradient(pts, grad));
            canvas.drawRect(SkRect::MakeXYWH(10, 2, 60, 10), p);
        }
        {
            SkPaint layer;
            layer.setMaskFilter(SkShaderMaskFilter::Make(SkShaders::LinearGradient(rampPts, ramp)));
            const SkRect bounds = SkRect::MakeXYWH(90, 62, 60, 16);
            canvas.saveLayer(&bounds, &layer);
            SkPaint p;
            p.setColor(SK_ColorWHITE);
            canvas.drawRect(bounds, p);
            canvas.restore();
        }
    }
};

GpuScene sceneWith(std::shared_ptr<const skia::VectorPainter> painter)
{
    GpuScene scene;
    scene.canvasSize = QSize(96, 64);
    scene.backgroundColor = Qt::black;
    GpuItem item;
    item.layer.vector = std::move(painter);
    item.layer.rect = QRectF(8, 8, 80, 40);
    item.layer.valid = true;
    scene.items.push_back(item);
    return scene;
}

// Straight glReadPixels: GlRuntime::readTarget goes through QOpenGLFramebufferObject::toImage,
// which assumes premultiplied pixels and would silently "fix" the alpha under test.
QImage readStraight(QOpenGLExtraFunctions *gl, const gl::GlTarget &target)
{
    QImage out(target.width, target.height, QImage::Format_RGBA8888);
    target.fbo->bind();
    gl->glFinish();
    gl->glReadPixels(0, 0, target.width, target.height, GL_RGBA, GL_UNSIGNED_BYTE, out.bits());
    target.fbo->release();
    return out;
}

bool near(QRgb a, QRgb b, int tol = 2)
{
    return qAbs(qRed(a) - qRed(b)) <= tol && qAbs(qGreen(a) - qGreen(b)) <= tol
        && qAbs(qBlue(a) - qBlue(b)) <= tol && qAbs(qAlpha(a) - qAlpha(b)) <= tol;
}

// Coverage summary of a straight-alpha image: total alpha mass, where that mass sits and its
// mean colour. Coarse enough to survive two antialiasers (Skia's raster AA quantizes edge
// coverage where QPainter's is exact-area), fine enough to catch a missing stroke, a flipped
// gradient or a dash pattern in the wrong units.
struct Coverage
{
    double mass = 0; // sum of alpha / 255
    QPointF centroid;
    double r = 0, g = 0, b = 0;
};

Coverage coverageOf(const QImage &image)
{
    Coverage c;
    double sx = 0, sy = 0;
    const QImage img = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        const QRgb *row = reinterpret_cast<const QRgb *>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            const double a = qAlpha(row[x]) / 255.0;
            if (a <= 0.0)
                continue;
            c.mass += a;
            sx += x * a;
            sy += y * a;
            c.r += qRed(row[x]) * a;
            c.g += qGreen(row[x]) * a;
            c.b += qBlue(row[x]) * a;
        }
    }
    if (c.mass > 0) {
        c.centroid = QPointF(sx / c.mass, sy / c.mass);
        c.r /= c.mass;
        c.g /= c.mass;
        c.b /= c.mass;
    }
    return c;
}

const QList<ShapeKind> &allShapeKinds()
{
    static const QList<ShapeKind> kinds = {
        ShapeKind::Rectangle,    ShapeKind::RoundedRectangle, ShapeKind::Square,
        ShapeKind::Ellipse,      ShapeKind::Triangle,         ShapeKind::RightTriangle,
        ShapeKind::Diamond,      ShapeKind::Pentagon,         ShapeKind::Hexagon,
        ShapeKind::Octagon,      ShapeKind::Parallelogram,    ShapeKind::Trapezoid,
        ShapeKind::Arrow,        ShapeKind::DoubleArrow,      ShapeKind::BlockArrow,
        ShapeKind::CurvedArrow,  ShapeKind::Chevron,          ShapeKind::SpeechBubble,
        ShapeKind::SpeechBubbleRect, ShapeKind::ThoughtBubble, ShapeKind::Callout,
        ShapeKind::Star,         ShapeKind::LightningBolt,    ShapeKind::Cloud,
        ShapeKind::Heart,        ShapeKind::Cross,            ShapeKind::Burst,
        ShapeKind::Banner,
    };
    return kinds;
}

Project shapeProject(const ShapeStyle &style)
{
    Project project;
    project.setResolution(160, 120);
    project.tracks().clear();
    project.tracks().append(Track{.type = TrackType::Shape});
    Clip clip;
    clip.id = QStringLiteral("shape");
    clip.type = ClipType::Shape;
    clip.timelineStart = 0;
    clip.timelineDuration = secondsToUs(1.0);
    clip.shapeStyle = style;
    clip.transformX.setKeyframe(0, 20.0);
    clip.transformY.setKeyframe(0, 10.0);
    clip.transformW.setKeyframe(0, 120.0);
    clip.transformH.setKeyframe(0, 100.0);
    project.tracks()[0].clips.append(clip);
    return project;
}

} // namespace

class SkiaTest : public QObject
{
    Q_OBJECT

private slots:
    void grContextAttaches();
    void paintToTargetRoundTrip();
    void restoresGlState();
    void rasterizeMatchesGpu();
    void cacheServesStaticPainters();
    void compositorRendersVectorLayer();
    void sceneUnchangedAfterSkiaUse();
    void allShapeKindsRasterize_data();
    void allShapeKindsRasterize();
    void shapePainterCacheKey();
    void shapeStrokeAlignAndBleed();
    void shapeCornerRadiusRoundsAnyKind();
    void shapeTrimAndDashRemoveMass();
    void shapeShadowOffsetsSilhouette();
    void keyframedShapeStrokeGrowsOverTime();
    void shapeTrimPathsDrawsPartOfTheOutline();
    void shapeWithOnePartDrawsTheSame_data();
    void shapeWithOnePartDrawsTheSame();
    void shapeLandsOnItsFractionalBox();
    void strokeTaperWaveAndRoundness();
    void taperedStrokeRoundCaps();
    void dripHangsBelowTheShape();
    void shapePartsStackMoveAndGroup();
    void shapePartsSaveAndAnimate();
    void shapeRepeaterDrawsCopies();
    void shapeWigglePathsMovesTheOutline();
    void shapeCartoonVfxOperators();
    void shapeGroupMergePaths();
    void shapeClippingGroupAndToneByPiece();
    void compositorDrawsShapeThroughSkia();
    void textPainterCacheKeys();
    void keyframedTextGrowsOverTime();
    void userFontImportResolvesAndRemoves();
    void systemFontFamiliesAreListed();
    void gradientFillSweepsTheBlock();
    void pathBendArchesTheLine();
    void emojiOutlineDrawsARing();
    void systemEmojiFallbackDraws();
    void textPrimitivesRender();
    void fragmentAnimationRendersPerCharacter();
    void bleedIsTimeInvariant();
    void softShadowFitsInsideTheBleed();
    void shadingLayersCompositeInOrder();
    void inkBoundsFollowTheStrokeWidth();
    void justifyWordSpacingAndStrike();
    void gradientOffsetShiftsColour();
    void wipeMaskRevealsBottomUp();
    void caretDrawsAfterLastVisibleFragment();
    void inlineCaretIsMonotonicOnALatinLine();
    void inlineCaretRunsRightToLeftInArabic();
    void inlineCaretNeverStopsInsideASinhalaConjunct();
    void inlineHitTestInvertsCaretRect();
    void inlineCaretOnEmptyAndBlankLines();
    void inlineSelectionSpansWrappedLines();
    void inlineLineAndWordNavigation();
    void inlineDecorRendersAndExportNeverCarriesIt();
    void arabicTextShapesRightToLeft();
    void layoutIsDeterministic();
    void textRangesRoundTripUtf16();
    void complexScriptsShapeWithoutMissingGlyphs();
    void characterPiecesNeverSplitShapingClusters();
    void skslEffectsCompileAndRender();
    void textLookRenders();
    void textPacksRender();
    void textRunsPaintWithTheirOwnColourAndSize();
    void textRunEffectsStayInsideTheirLetters();
    void textRunOpacityScriptAndShrinkToFit();
};

void SkiaTest::grContextAttaches()
{
    if (!GpuEffectExecutor::instance().isAvailable())
        QSKIP("GL unavailable");
    bool ok = false;
    gl::runtime().exec([&] { ok = skia::SkiaRuntime::acquire(gl::runtime()) != nullptr; });
    QVERIFY(ok);
    QVERIFY(gl::runtime().skia);
}

void SkiaTest::paintToTargetRoundTrip()
{
    if (!GpuEffectExecutor::instance().isAvailable())
        QSKIP("GL unavailable");
    QImage out;
    gl::runtime().exec([&] {
        gl::GlRuntime &rt = gl::runtime();
        auto *sk = skia::SkiaRuntime::acquire(rt);
        QVERIFY(sk);
        gl::GlTarget target = sk->paintToTarget(rt, rt.functions(), TwoSquares());
        QVERIFY(target.isValid());
        out = readStraight(rt.functions(), target);
        rt.releaseTarget(std::move(target));
    });
    QCOMPARE(out.size(), QSize(80, 40));
    // Row 0 is the top: the squares sit in rows 10..30, nowhere near the bottom edge.
    QVERIFY2(near(out.pixel(12, 12), qRgba(255, 0, 0, 255)), qPrintable(QString::number(out.pixel(12, 12), 16)));
    QVERIFY2(near(out.pixel(2, 2), qRgba(0, 0, 0, 0)), qPrintable(QString::number(out.pixel(2, 2), 16)));
    QVERIFY2(near(out.pixel(12, 35), qRgba(0, 0, 0, 0)), qPrintable(QString::number(out.pixel(12, 35), 16)));
    QVERIFY2(near(out.pixel(50, 20), qRgba(255, 0, 0, 128), 3), qPrintable(QString::number(out.pixel(50, 20), 16)));
}

void SkiaTest::restoresGlState()
{
    if (!GpuEffectExecutor::instance().isAvailable())
        QSKIP("GL unavailable");
    gl::runtime().exec([&] {
        gl::GlRuntime &rt = gl::runtime();
        QOpenGLExtraFunctions *gl = rt.functions();
        auto *sk = skia::SkiaRuntime::acquire(rt);
        QVERIFY(sk);
        gl::GlTarget target = sk->paintToTarget(rt, gl, TwoSquares());
        QVERIFY(target.isValid());
        rt.releaseTarget(std::move(target));

        QCOMPARE(gl->glIsEnabled(GL_SCISSOR_TEST), GLboolean(GL_FALSE));
        QCOMPARE(gl->glIsEnabled(GL_STENCIL_TEST), GLboolean(GL_FALSE));
        QCOMPARE(gl->glIsEnabled(GL_DEPTH_TEST), GLboolean(GL_FALSE));
        QCOMPARE(gl->glIsEnabled(GL_BLEND), GLboolean(GL_FALSE));
        GLboolean mask[4] = {};
        gl->glGetBooleanv(GL_COLOR_WRITEMASK, mask);
        QVERIFY(mask[0] && mask[1] && mask[2] && mask[3]);
        GLint v = -1;
        gl->glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &v);
        QCOMPARE(v, 0);
        gl->glGetIntegerv(GL_ACTIVE_TEXTURE, &v);
        QCOMPARE(v, GLint(GL_TEXTURE0));
        gl->glGetIntegerv(GL_UNPACK_ALIGNMENT, &v);
        QCOMPARE(v, 4);
        gl->glGetIntegerv(GL_UNPACK_ROW_LENGTH, &v);
        QCOMPARE(v, 0);
        gl->glGetIntegerv(GL_FRAMEBUFFER_BINDING, &v);
        QCOMPARE(v, 0);
        gl->glGetIntegerv(GL_CURRENT_PROGRAM, &v);
        QCOMPARE(v, 0);
    });
}

void SkiaTest::rasterizeMatchesGpu()
{
    const QImage cpu = skia::SkiaRuntime::rasterize(TwoSquares()).convertToFormat(QImage::Format_RGBA8888);
    QCOMPARE(cpu.size(), QSize(80, 40));
    QVERIFY(near(cpu.pixel(12, 12), qRgba(255, 0, 0, 255)));
    QVERIFY(near(cpu.pixel(2, 2), qRgba(0, 0, 0, 0)));
    QVERIFY(near(cpu.pixel(50, 20), qRgba(255, 0, 0, 128), 3));

    if (!GpuEffectExecutor::instance().isAvailable())
        QSKIP("GL unavailable");
    QImage gpu;
    gl::runtime().exec([&] {
        gl::GlRuntime &rt = gl::runtime();
        auto *sk = skia::SkiaRuntime::acquire(rt);
        QVERIFY(sk);
        gl::GlTarget target = sk->paintToTarget(rt, rt.functions(), TwoSquares());
        QVERIFY(target.isValid());
        gpu = readStraight(rt.functions(), target);
        rt.releaseTarget(std::move(target));
    });
    for (int y = 0; y < 40; y += 4)
        for (int x = 0; x < 80; x += 4)
            QVERIFY2(near(cpu.pixel(x, y), gpu.pixel(x, y), 3),
                     qPrintable(QStringLiteral("(%1,%2) cpu %3 gpu %4").arg(x).arg(y)
                                    .arg(cpu.pixel(x, y), 8, 16).arg(gpu.pixel(x, y), 8, 16)));
}

void SkiaTest::cacheServesStaticPainters()
{
    if (!GpuEffectExecutor::instance().isAvailable())
        QSKIP("GL unavailable");
    gl::runtime().exec([&] {
        gl::GlRuntime &rt = gl::runtime();
        auto *sk = skia::SkiaRuntime::acquire(rt);
        QVERIFY(sk);
        const auto before = sk->stats();

        const TwoSquares cached(0x5ca1ab1e);
        gl::GlTarget a = sk->paintToTarget(rt, rt.functions(), cached);
        gl::GlTarget b = sk->paintToTarget(rt, rt.functions(), cached);
        QVERIFY(a.isValid() && b.isValid());
        // Both are the caller's: distinct targets, identical pixels.
        QVERIFY(a.texture() != b.texture());
        QCOMPARE(readStraight(rt.functions(), a), readStraight(rt.functions(), b));
        rt.releaseTarget(std::move(a));
        rt.releaseTarget(std::move(b));

        auto after = sk->stats();
        QCOMPARE(after.paints - before.paints, quint64(1));
        QCOMPARE(after.cacheMisses - before.cacheMisses, quint64(1));
        QCOMPARE(after.cacheHits - before.cacheHits, quint64(1));

        // Key 0 never touches the cache.
        const TwoSquares live;
        rt.releaseTarget(sk->paintToTarget(rt, rt.functions(), live));
        rt.releaseTarget(sk->paintToTarget(rt, rt.functions(), live));
        const auto end = sk->stats();
        QCOMPARE(end.paints - after.paints, quint64(2));
        QCOMPARE(end.cacheHits, after.cacheHits);
        QCOMPARE(end.cacheMisses, after.cacheMisses);
    });
}

void SkiaTest::compositorRendersVectorLayer()
{
    if (!GpuCompositor::isAvailable())
        QSKIP("GL unavailable");
    const QImage out = GpuCompositor::render(sceneWith(std::make_shared<TwoSquares>(0x1))).convertToFormat(QImage::Format_RGB32);
    QCOMPARE(out.size(), QSize(96, 64));
    // Layer placed at (8,8): the opaque square lands at (18..38, 18..38), the half-alpha one at
    // (48..68, 18..38) and composites to half red over black.
    QVERIFY2(near(out.pixel(20, 20) | 0xff000000u, qRgb(255, 0, 0), 3), qPrintable(QString::number(out.pixel(20, 20), 16)));
    QVERIFY2(near(out.pixel(58, 28) | 0xff000000u, qRgb(128, 0, 0), 4), qPrintable(QString::number(out.pixel(58, 28), 16)));
    QVERIFY2(near(out.pixel(4, 4) | 0xff000000u, qRgb(0, 0, 0), 2), qPrintable(QString::number(out.pixel(4, 4), 16)));
    QVERIFY2(near(out.pixel(20, 55) | 0xff000000u, qRgb(0, 0, 0), 2), qPrintable(QString::number(out.pixel(20, 55), 16)));
}

// A plain image scene must render identically before and after Skia has drawn: any GL state
// Skia leaves behind (scissor, stencil, blend, bound VAO) would show up here.
void SkiaTest::sceneUnchangedAfterSkiaUse()
{
    if (!GpuCompositor::isAvailable())
        QSKIP("GL unavailable");
    QImage still(40, 30, QImage::Format_RGBA8888);
    still.fill(qRgba(30, 200, 90, 255));
    for (int y = 10; y < 20; ++y)
        for (int x = 10; x < 30; ++x)
            still.setPixel(x, y, qRgba(255, 255, 0, 128));

    GpuScene scene;
    scene.canvasSize = QSize(64, 48);
    scene.backgroundColor = QColor(10, 20, 30);
    GpuItem item;
    item.layer.source = still;
    item.layer.rect = QRectF(5, 5, 40, 30);
    item.layer.rotation = 15.0;
    item.layer.opacity = 0.8;
    item.layer.valid = true;
    scene.items.push_back(item);

    const QImage before = GpuCompositor::render(scene);
    QVERIFY(!before.isNull());
    QVERIFY(!GpuCompositor::render(sceneWith(std::make_shared<TwoSquares>())).isNull());
    const QImage after = GpuCompositor::render(scene);
    QCOMPARE(after, before);
}

namespace {

// A shape with one fill and one stroke layer, the way the catalog builds them.
ShapeStyle shapeStyleWith(ShapeKind kind, const QColor &fill, double strokeWidth = 5.0,
                          const QColor &stroke = QColor(20, 200, 60))
{
    ShapeStyle style;
    style.kind = kind;
    style.layers = defaultShapeLayers(fill, QColor(40, 40, 220), stroke, strokeWidth);
    return style;
}

QImage rasterShape(const ShapeStyle &style, int w, int h, double scale = 1.0, double timeSec = 0.0)
{
    const skia::ShapePainterResult painted = skia::makeShapePainter(style, w, h, scale, timeSec);
    return skia::SkiaRuntime::rasterize(*painted.painter);
}

// Alpha mass inside / outside a rect of the raster.
double massInside(const QImage &image, const QRect &rect)
{
    double mass = 0;
    const QImage img = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        const QRgb *row = reinterpret_cast<const QRgb *>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x)
            if (rect.contains(x, y))
                mass += qAlpha(row[x]) / 255.0;
    }
    return mass;
}

} // namespace

// Every ShapeKind × paint variant rasterizes to something: a solid fill, a gradient fill, a
// dashed stroke and a soft shadow all leave ink, and all of it inside the painter's image.
void SkiaTest::allShapeKindsRasterize_data()
{
    QTest::addColumn<int>("kind");
    QTest::addColumn<QString>("variant");
    for (ShapeKind kind : allShapeKinds()) {
        for (const char *variant : {"solid", "gradient", "dash", "shadow"}) {
            const QByteArray name = shapeKindToString(kind).toUtf8() + "/" + variant;
            QTest::newRow(name.constData()) << int(kind) << QString::fromLatin1(variant);
        }
    }
}

void SkiaTest::allShapeKindsRasterize()
{
    QFETCH(int, kind);
    QFETCH(QString, variant);

    ShapeStyle style = shapeStyleWith(ShapeKind(kind), QColor(220, 40, 40));
    style.cornerRadius = 12.0;
    if (variant == QLatin1String("gradient")) {
        style.layers[0].paint.kind = TextPaintKind::Gradient;
        style.layers[0].paint.gradient.angle = 30.0;
        style.layers[1].enabled = false;
    } else if (variant == QLatin1String("dash")) {
        style.layers[0].enabled = false;
        style.layers[1].dash = StrokeDash::Dash;
        style.layers[1].strokeAlign = StrokeAlign::Center;
    } else if (variant == QLatin1String("shadow")) {
        style.layers.prepend(shadowLayer(Qt::black, 6.0, 6.0, 8.0, 0.8));
    }

    const int w = 150;
    const int h = 110;
    const skia::ShapePainterResult painted = skia::makeShapePainter(style, w, h, 0.8);
    QVERIFY(painted.painter);
    QVERIFY(painted.rect.width() > w && painted.rect.height() > h);
    QCOMPARE(painted.painter->size(), painted.rect.size().toSize());
    const QImage image = skia::SkiaRuntime::rasterize(*painted.painter);
    const Coverage c = coverageOf(image);
    QVERIFY2(c.mass > 100, qPrintable(QStringLiteral("mass %1").arg(c.mass)));
    if (variant == QLatin1String("solid"))
        QVERIFY2(c.r > c.g && c.r > c.b, qPrintable(QStringLiteral("rgb %1 %2 %3").arg(c.r).arg(c.g).arg(c.b)));
    if (variant == QLatin1String("gradient")) // red → blue
        QVERIFY2(c.r > c.g && c.b > c.g, qPrintable(QStringLiteral("rgb %1 %2 %3").arg(c.r).arg(c.g).arg(c.b)));
    if (variant == QLatin1String("dash"))
        QVERIFY2(c.g > c.r, qPrintable(QStringLiteral("rgb %1 %2 %3").arg(c.r).arg(c.g).arg(c.b)));
    // Nothing touches the outermost pixel ring: the bleed is wide enough.
    QCOMPARE(massInside(image, QRect(0, 0, image.width(), 1)), 0.0);
    QCOMPARE(massInside(image, QRect(0, image.height() - 1, image.width(), 1)), 0.0);
}

// After Effects' Trim Paths (0.26): half the outline leaves about half the ink of the stroke, the
// offset moves which half, and the shape operators survive a save.
void SkiaTest::shapeTrimPathsDrawsPartOfTheOutline()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Rectangle, QColor(0, 0, 0, 0), 6.0, Qt::white);
    style.layers[0].enabled = false; // stroke only
    const QImage whole = rasterShape(style, 100, 100);
    style.trimEnd = 50.0;
    const QImage half = rasterShape(style, 100, 100);
    const double all = massInside(whole, whole.rect());
    const double part = massInside(half, half.rect());
    QVERIFY2(part > all * 0.35 && part < all * 0.65, qPrintable(QStringLiteral("%1 of %2").arg(part).arg(all)));
    // Offset 180° is the other half: together they cover what the whole outline does.
    style.trimOffset = 180.0;
    const QImage other = rasterShape(style, 100, 100);
    QVERIFY(massInside(other, other.rect()) > all * 0.35);
    QVERIFY(other != half);
    // Start = End draws nothing.
    style.trimStart = 50.0;
    QCOMPARE(massInside(rasterShape(style, 100, 100), QRect(0, 0, 400, 400)), 0.0);

    const ShapeStyle back = shapeStyleFromJson(shapeStyleToJson(style));
    QCOMPARE(back.trimStart, 50.0);
    QCOMPARE(back.trimEnd, 50.0);
    QCOMPARE(back.trimOffset, 180.0);
    // A shape without operators saves none of their keys.
    QVERIFY(!shapeStyleToJson(shapeStyleWith(ShapeKind::Rectangle, Qt::red)).contains(QStringLiteral("trimEnd")));
}

namespace {

// A painter's image put where its rect says, on a transparent canvas offset by (pad, pad).
QImage placed(const skia::ShapePainterResult &painted, int canvasW, int canvasH, int pad)
{
    QImage canvas(canvasW, canvasH, QImage::Format_ARGB32_Premultiplied);
    canvas.fill(Qt::transparent);
    QPainter p(&canvas);
    p.drawImage(QPointF(painted.rect.x() + pad, painted.rect.y() + pad), skia::SkiaRuntime::rasterize(*painted.painter));
    p.end();
    return canvas;
}

int maxChannelDifference(const QImage &a, const QImage &b)
{
    int worst = 0;
    for (int y = 0; y < a.height(); ++y) {
        const QRgb *ra = reinterpret_cast<const QRgb *>(a.constScanLine(y));
        const QRgb *rb = reinterpret_cast<const QRgb *>(b.constScanLine(y));
        for (int x = 0; x < a.width(); ++x) {
            worst = qMax(worst, qAbs(qRed(ra[x]) - qRed(rb[x])));
            worst = qMax(worst, qAbs(qGreen(ra[x]) - qGreen(rb[x])));
            worst = qMax(worst, qAbs(qBlue(ra[x]) - qBlue(rb[x])));
            worst = qMax(worst, qAbs(qAlpha(ra[x]) - qAlpha(rb[x])));
        }
    }
    return worst;
}

QColor pixelAt(const QImage &image, int x, int y)
{
    return QColor::fromRgba(image.convertToFormat(QImage::Format_ARGB32).pixel(x, y));
}

// A plain red or blue rectangle part, no stroke, centred at (x, y) in the layer.
ShapePart rectPart(const QString &id, const QColor &colour, double w, double h, double x = 0.0, double y = 0.0)
{
    ShapePart part;
    part.id = id;
    part.name = id;
    part.width = w;
    part.height = h;
    part.shape = shapeStyleWith(ShapeKind::Rectangle, colour, 0.0);
    part.transform.x = x;
    part.transform.y = y;
    return part;
}

} // namespace

// Contents (0.28): a plain shape turned into a layer with one part draws the same pixels, so the
// templates in Stock and every saved project look exactly as before once a part is added.
// A shape whose box grows by fractions of a pixel (a pop, a zoom) lands centred on it every frame: the image is
// drawn at whole pixels but placed on the box as it is (Jorge, 2026-10-30: logos and pictures shook).
// 0.28 stage 5: After Effects' Taper and Wave thin the stroke (less of it painted than the plain one), they survive
// saving and loading, and a rounded star's outline differs from the sharp one.
void SkiaTest::strokeTaperWaveAndRoundness()
{
    const auto greenPixels = [](const QImage &img) {
        int n = 0;
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x) {
                const QColor c = img.pixelColor(x, y);
                n += (c.green() > 128 && c.red() < 100 && c.alpha() > 128) ? 1 : 0;
            }
        return n;
    };
    ShapeStyle plain;
    plain.kind = ShapeKind::Ellipse;
    plain.layers = {strokeLayer(24.0, QColor(0, 255, 0))};
    plain.layers[0].strokeAlign = StrokeAlign::Center;
    const int full = greenPixels(placed(skia::makeShapePainter(plain, 300, 300, 1.0), 500, 500, 100));
    QVERIFY(full > 1000);

    ShapeStyle tapered = plain;
    tapered.layers[0].taperStartLength = 50.0;
    tapered.layers[0].taperEndLength = 50.0;
    const int thin = greenPixels(placed(skia::makeShapePainter(tapered, 300, 300, 1.0), 500, 500, 100));
    QVERIFY2(thin < full * 0.8 && thin > full * 0.2, qPrintable(QStringLiteral("%1 vs %2").arg(thin).arg(full)));

    ShapeStyle waved = plain;
    waved.layers[0].waveAmount = 80.0;
    waved.layers[0].waveLength = 30.0;
    const int wavy = greenPixels(placed(skia::makeShapePainter(waved, 300, 300, 1.0), 500, 500, 100));
    QVERIFY2(wavy < full * 0.9, qPrintable(QStringLiteral("%1 vs %2").arg(wavy).arg(full)));

    // Saved and read back.
    const ShapeStyle back = shapeStyleFromJson(shapeStyleToJson(tapered));
    QCOMPARE(back.layers.at(0).taperStartLength, 50.0);
    QCOMPARE(back.layers.at(0).taperEndLength, 50.0);

    // A star with rounded points draws differently from the sharp one.
    ShapeStyle star;
    star.kind = ShapeKind::Star;
    star.layers = {solidFillLayer(QColor(0, 255, 0))};
    const int sharp = greenPixels(placed(skia::makeShapePainter(star, 300, 300, 1.0), 500, 500, 100));
    star.outerRoundness = 100.0;
    const int round = greenPixels(placed(skia::makeShapePainter(star, 300, 300, 1.0), 500, 500, 100));
    QVERIFY2(qAbs(round - sharp) > sharp / 50, qPrintable(QStringLiteral("%1 vs %2").arg(round).arg(sharp)));
    QCOMPARE(shapeStyleFromJson(shapeStyleToJson(star)).outerRoundness, 100.0);
}

// 0.32 (cartoon packs): a tapered open stroke with round caps ends in half circles of its width (a brush's round
// head), butt caps stop flat; a thick band round a tight bend has no hole punched on the inside.
void SkiaTest::taperedStrokeRoundCaps()
{
    const auto greenPixels = [](const QImage &img) {
        int n = 0;
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x) {
                const QColor c = img.pixelColor(x, y);
                n += (c.green() > 128 && c.red() < 100 && c.alpha() > 128) ? 1 : 0;
            }
        return n;
    };
    ShapeStyle brush;
    brush.kind = ShapeKind::Custom;
    brush.customPath = QStringLiteral("M 0 50 L 100 50");
    brush.layers = {strokeLayer(40.0, QColor(0, 255, 0))};
    brush.layers[0].strokeAlign = StrokeAlign::Center;
    brush.layers[0].taperStartLength = 30.0;
    brush.layers[0].cap = StrokeCap::Butt;
    const int butt = greenPixels(placed(skia::makeShapePainter(brush, 300, 300, 1.0), 500, 500, 100));
    brush.layers[0].cap = StrokeCap::Round;
    const QImage roundImg = placed(skia::makeShapePainter(brush, 300, 300, 1.0), 500, 500, 100);
    const int round = greenPixels(roundImg);
    // The head's half circle: π · 20² / 2 ≈ 628 px more.
    QVERIFY2(round - butt > 400 && round - butt < 900, qPrintable(QStringLiteral("%1 vs %2").arg(round).arg(butt)));
    QVERIFY(roundImg.pixelColor(100 + 300 + 12, 100 + 150).green() > 128);

    // A tight U, much thicker than its bend: filled through, no hole at the inside of the bend.
    ShapeStyle bend = brush;
    bend.customPath = QStringLiteral("M 30 0 L 30 60 C 30 75 40 75 40 60 L 40 0");
    bend.layers[0].width = 60.0;
    bend.layers[0].taperStartLength = 10.0;
    const QImage bent = placed(skia::makeShapePainter(bend, 300, 300, 1.0), 500, 500, 100);
    QVERIFY(bent.pixelColor(100 + 105, 100 + 100).green() > 128);
}

// 0.32 (cartoon packs): Drip hangs fingers of liquid below a shape (none above it), Drop fall moves their bulbs
// further down as separate drops, and the values survive saving.
void SkiaTest::dripHangsBelowTheShape()
{
    const auto greenIn = [](const QImage &img, int y0, int y1) {
        int n = 0;
        for (int y = qMax(0, y0); y < qMin(img.height(), y1); ++y)
            for (int x = 0; x < img.width(); ++x) {
                const QColor c = img.pixelColor(x, y);
                n += (c.green() > 128 && c.red() < 100 && c.alpha() > 128) ? 1 : 0;
            }
        return n;
    };
    ShapeStyle blob;
    blob.kind = ShapeKind::Ellipse;
    blob.layers = {solidFillLayer(QColor(0, 255, 0))};
    // Box 200×200 at (100, 100) on a 500×600 canvas: the shape ends at y 300.
    const QImage plain = placed(skia::makeShapePainter(blob, 200, 200, 1.0), 500, 600, 100);
    QCOMPARE(greenIn(plain, 305, 600), 0);

    ShapeStyle dripping = blob;
    dripping.dripLength = 120.0;
    dripping.dripCount = 4.0;
    dripping.dripWidth = 24.0;
    QVERIFY(dripping.hasDrip());
    const QImage hung = placed(skia::makeShapePainter(dripping, 200, 200, 1.0), 500, 600, 100);
    QVERIFY2(greenIn(hung, 305, 600) > 1000, qPrintable(QString::number(greenIn(hung, 305, 600))));
    QCOMPARE(greenIn(hung, 0, 95), 0); // nothing drips upwards
    QVERIFY(greenIn(hung, 445, 600) == 0); // no finger is longer than its length plus its bulb

    dripping.dripFall = 160.0;
    const QImage fallen = placed(skia::makeShapePainter(dripping, 200, 200, 1.0), 500, 600, 100);
    QVERIFY2(greenIn(fallen, 445, 600) > 100, qPrintable(QString::number(greenIn(fallen, 445, 600))));

    const ShapeStyle back = shapeStyleFromJson(shapeStyleToJson(dripping));
    QCOMPARE(back.dripLength, 120.0);
    QCOMPARE(back.dripCount, 4.0);
    QCOMPARE(back.dripFall, 160.0);
    QVERIFY(!shapeStyleToJson(blob).contains(QStringLiteral("dripLength")));
}

void SkiaTest::shapeLandsOnItsFractionalBox()
{
    ShapeStyle style;
    style.kind = ShapeKind::Ellipse;
    style.layers = {strokeLayer(6.0, QColor(0, 255, 0)), solidFillLayer(Qt::white)};
    ShapeStyle parts = shapeWithParts(style, 100.0, 100.0, QStringLiteral("Elipse 1"));
    for (const ShapeStyle &s : {style, parts}) {
        for (double side : {100.0, 100.3, 100.5, 100.7, 151.49, 151.51}) {
            skia::ShapePaintRequest request;
            request.style = s;
            request.layoutRect = QRectF(400.0 - side / 2.0, 300.0 - side / 2.0, side, side);
            const skia::ShapePainterResult painted = skia::makeShapePainter(request);
            QVERIFY(painted.painter);
            QVERIFY2(qAbs(painted.rect.center().x() - 400.0) < 1e-6 && qAbs(painted.rect.center().y() - 300.0) < 1e-6,
                     qPrintable(QStringLiteral("side %1: centre %2, %3").arg(side).arg(painted.rect.center().x())
                                    .arg(painted.rect.center().y())));
        }
    }
}

void SkiaTest::shapeWithOnePartDrawsTheSame_data()
{
    QTest::addColumn<QString>("variant");
    for (const char *v : {"rect-stroke", "star-shadow", "ellipse-gradient", "custom-trim", "repeater"})
        QTest::newRow(v) << QString::fromLatin1(v);
}

void SkiaTest::shapeWithOnePartDrawsTheSame()
{
    QFETCH(QString, variant);
    ShapeStyle style = shapeStyleWith(ShapeKind::Rectangle, QColor(220, 40, 40), 6.0);
    if (variant == QLatin1String("star-shadow")) {
        style.kind = ShapeKind::Star;
        style.layers.prepend(shadowLayer(Qt::black, 6.0, 6.0, 8.0, 0.8));
    } else if (variant == QLatin1String("ellipse-gradient")) {
        style.kind = ShapeKind::Ellipse;
        style.layers[0].paint.kind = TextPaintKind::Gradient;
    } else if (variant == QLatin1String("custom-trim")) {
        style.kind = ShapeKind::Custom;
        style.customPath = QStringLiteral("M 0 0 L 100 20 L 60 100 Z");
        style.trimEnd = 70.0;
    } else if (variant == QLatin1String("repeater")) {
        style.repeatCopies = 3.0;
        style.repeatX = 40.0;
    }
    const int w = 150;
    const int h = 110;
    const double scale = 0.8;
    const ShapeStyle parts = shapeWithParts(style, w / scale, h / scale, QStringLiteral("Forma 1"));
    QVERIFY(parts.hasParts());
    const QImage before = placed(skia::makeShapePainter(style, w, h, scale), 600, 600, 200);
    const QImage after = placed(skia::makeShapePainter(parts, w, h, scale), 600, 600, 200);
    QVERIFY(massInside(before, before.rect()) > 100);
    const int diff = maxChannelDifference(before, after);
    QVERIFY2(diff <= 3, qPrintable(QStringLiteral("max channel difference %1").arg(diff)));
}

// Parts stack as After Effects lists them (the first on top), move by their own position, fade
// by their opacity, and a group turns its parts together.
void SkiaTest::shapePartsStackMoveAndGroup()
{
    ShapeStyle style;
    style.layers.clear();
    style.partsRefWidth = 200.0;
    style.partsRefHeight = 200.0;
    style.parts.push_back(rectPart(QStringLiteral("p1"), Qt::red, 100.0, 100.0, 20.0, 0.0));  // top
    style.parts.push_back(rectPart(QStringLiteral("p2"), Qt::blue, 100.0, 100.0, -20.0, 0.0)); // under
    const skia::ShapePainterResult painted = skia::makeShapePainter(style, 200, 200, 1.0);
    const QImage image = placed(painted, 400, 400, 100);
    // Layer centre is (100, 100) + pad; the overlap of the two is around x = 100.
    QCOMPARE(pixelAt(image, 200, 200).red(), 255);
    QCOMPARE(pixelAt(image, 200, 200).blue(), 0);
    QCOMPARE(pixelAt(image, 200 - 60, 200).blue(), 255); // only the blue one reaches there
    QCOMPARE(pixelAt(image, 200 + 60, 200).red(), 255);

    // Half opacity on the top part lets the blue through where they overlap.
    style.parts[0].transform.opacity = 50.0;
    const QImage faded = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    const QColor mix = pixelAt(faded, 200, 200);
    QVERIFY2(mix.red() > 90 && mix.blue() > 90, qPrintable(mix.name()));

    // A group of one wide part, turned 90°: the ink stands tall.
    ShapeStyle grouped;
    grouped.layers.clear();
    grouped.partsRefWidth = 200.0;
    grouped.partsRefHeight = 200.0;
    ShapePart group;
    group.id = QStringLiteral("g1");
    group.group = true;
    group.transform.rotation = 90.0;
    group.children.push_back(rectPart(QStringLiteral("p3"), Qt::red, 160.0, 40.0));
    grouped.parts.push_back(group);
    const QImage tall = placed(skia::makeShapePainter(grouped, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(tall, 200, 200 + 70).red(), 255); // down the middle
    QCOMPARE(pixelAt(tall, 200 + 70, 200).alpha(), 0);  // not along the old width

    // A hidden part draws nothing.
    grouped.parts[0].visible = false;
    const QImage hidden = placed(skia::makeShapePainter(grouped, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(massInside(hidden, hidden.rect()), 0.0);
}

// Parts and their keys survive a save, their own keys animate them, and the layer counts as
// animated when only a part is.
void SkiaTest::shapePartsSaveAndAnimate()
{
    ShapeStyle style = shapeWithParts(shapeStyleWith(ShapeKind::Ellipse, Qt::red, 4.0), 300.0, 200.0,
                                      QStringLiteral("Elipse 1"));
    QCOMPARE(style.parts.size(), size_t(1));
    QCOMPARE(style.parts[0].id, QStringLiteral("p1"));
    QCOMPARE(mintShapePartId(style), QStringLiteral("p2"));
    ShapePart group;
    group.id = mintShapePartId(style);
    group.name = QStringLiteral("Grupo 1");
    group.group = true;
    group.blend = BlendMode::Screen;
    group.transform.skew = 15.0;
    group.children.push_back(rectPart(QStringLiteral("p3"), Qt::blue, 50.0, 60.0, 10.0, -5.0));
    style.parts.insert(style.parts.begin(), group);
    QVERIFY(!style.isAnimated());

    KeyframeTrack<double> x;
    x.setKeyframe(0, 0.0);
    x.setKeyframe(1000000, 100.0);
    findShapePart(style.parts, QStringLiteral("p3"))->keyframes.insert(QStringLiteral("x"), x);
    QVERIFY(style.isAnimated());
    const ShapeStyle mid = style.resolvedAt(500000);
    const ShapePart *moved = findShapePart(mid.parts, QStringLiteral("p3"));
    QVERIFY(moved);
    QVERIFY(qAbs(moved->transform.x - 50.0) < 25.0 && moved->transform.x > 1.0);

    const ShapeStyle back = shapeStyleFromJson(shapeStyleToJson(style));
    QCOMPARE(back.parts.size(), size_t(2));
    QCOMPARE(back.partsRefWidth, 300.0);
    QCOMPARE(back.parts[0].name, QStringLiteral("Grupo 1"));
    QVERIFY(back.parts[0].group);
    QCOMPARE(back.parts[0].blend, BlendMode::Screen);
    QCOMPARE(back.parts[0].transform.skew, 15.0);
    const ShapePart *inner = findShapePart(back.parts, QStringLiteral("p3"));
    QVERIFY(inner);
    QCOMPARE(inner->width, 50.0);
    QCOMPARE(inner->transform.y, -5.0);
    QVERIFY(inner->keyframes.contains(QStringLiteral("x")));
    QCOMPARE(back.parts[1].shape.kind, ShapeKind::Ellipse);
    // Saving again gives the same layer (the parts are all there, in the same order).
    QCOMPARE(shapeStyleHash(shapeStyleFromJson(shapeStyleToJson(back))), shapeStyleHash(back));
    // A plain shape still saves without any of it.
    QVERIFY(!shapeStyleToJson(shapeStyleWith(ShapeKind::Rectangle, Qt::red)).contains(QStringLiteral("parts")));
}

// The repeater (0.26): three copies 120 px apart widen the painter and triple the ink, and the
// copies fade from the start to the end opacity.
void SkiaTest::shapeRepeaterDrawsCopies()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Rectangle, Qt::red, 0.0);
    const skia::ShapePainterResult one = skia::makeShapePainter(style, 100, 100, 1.0, 0.0);
    style.repeatCopies = 3.0;
    style.repeatX = 120.0;
    const skia::ShapePainterResult three = skia::makeShapePainter(style, 100, 100, 1.0, 0.0);
    QVERIFY(three.painter->size().width() >= one.painter->size().width() + 240);
    const QImage a = skia::SkiaRuntime::rasterize(*one.painter);
    const QImage b = skia::SkiaRuntime::rasterize(*three.painter);
    const double inkOne = massInside(a, a.rect());
    const double inkThree = massInside(b, b.rect());
    QVERIFY2(qAbs(inkThree - 3.0 * inkOne) < inkOne * 0.05, qPrintable(QStringLiteral("%1 vs %2").arg(inkThree).arg(inkOne)));
    style.repeatEndOpacity = 0.0;
    const QImage faded = skia::SkiaRuntime::rasterize(*skia::makeShapePainter(style, 100, 100, 1.0, 0.0).painter);
    QVERIFY(massInside(faded, faded.rect()) < inkThree * 0.7);
}

// Wiggle Paths (0.26): the outline moves off the box, differently from one second to the next
// when it has a speed, and not at all while its size is 0.
void SkiaTest::shapeWigglePathsMovesTheOutline()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Ellipse, Qt::red, 0.0);
    const QImage still = rasterShape(style, 100, 100);
    style.wiggleSize = 8.0;
    style.wiggleDetail = 10.0;
    style.wiggleSpeed = 2.0;
    const QImage at0 = rasterShape(style, 100, 100, 1.0, 0.0);
    const QImage at1 = rasterShape(style, 100, 100, 1.0, 0.3);
    QVERIFY(at0 != at1);
    QVERIFY(at0.size() != still.size()); // the wiggle's reach is in the bleed
    QVERIFY(shapeTimeDrivenPaint(style));
    style.wiggleSpeed = 0.0;
    QVERIFY(!shapeTimeDrivenPaint(style));
    QCOMPARE(rasterShape(style, 100, 100, 1.0, 0.0), rasterShape(style, 100, 100, 1.0, 0.7));
}

// plan-vfx C, D, E (0.32): the inner tone, break apart and the stepped wiggle / zig zag.
void SkiaTest::shapeCartoonVfxOperators()
{
    // C. Inner tone: a copy moved up 20 px leaves a blue band along the bottom inside the red disc, hard-edged.
    ShapeStyle disc = shapeStyleWith(ShapeKind::Ellipse, Qt::red, 0.0);
    TextShadingLayer tone = solidFillLayer(Qt::blue, QStringLiteral("tone"));
    tone.innerTone = true;
    tone.offsetY = -20.0;
    disc.layers.append(tone);
    const QImage toned = placed(skia::makeShapePainter(disc, 100, 100, 1.0), 300, 300, 100);
    QVERIFY2(pixelAt(toned, 150, 100 + 92).blue() > 200, qPrintable(pixelAt(toned, 150, 192).name()));
    QVERIFY(pixelAt(toned, 150, 100 + 50).red() > 200);
    QVERIFY(pixelAt(toned, 150, 100 + 8).red() > 200);
    QCOMPARE(pixelAt(toned, 150, 100 + 115).alpha(), 0); // nothing below the disc
    disc.layers.last().toneInvert = true;                 // where the copy reaches: the upper part
    const QImage inverted = placed(skia::makeShapePainter(disc, 100, 100, 1.0), 300, 300, 100);
    QVERIFY(pixelAt(inverted, 150, 100 + 50).blue() > 200);
    QVERIFY(pixelAt(inverted, 150, 100 + 92).red() > 200);

    // D. Break apart: holes open inside and the shape is gone at 100 %.
    ShapeStyle blob = shapeStyleWith(ShapeKind::Ellipse, Qt::red, 0.0);
    blob.erodeSize = 30.0;
    const double whole = massInside(rasterShape(blob, 200, 200), QRect(0, 0, 400, 400));
    blob.erodeAmount = 35.0;
    const QImage early = rasterShape(blob, 200, 200);
    const double partly = massInside(early, early.rect());
    blob.erodeAmount = 75.0;
    const double most = massInside(rasterShape(blob, 200, 200), early.rect());
    blob.erodeAmount = 100.0;
    const double gone = massInside(rasterShape(blob, 200, 200), early.rect());
    QVERIFY2(partly < whole * 0.97 && partly > whole * 0.3, qPrintable(QStringLiteral("%1 / %2").arg(partly).arg(whole)));
    QVERIFY2(most < partly, qPrintable(QStringLiteral("%1 / %2").arg(most).arg(partly)));
    QCOMPARE(gone, 0.0);
    // Strips: stretched holes still eat the shape.
    blob.erodeAmount = 50.0;
    blob.erodeStretch = 5.0;
    blob.erodeAngle = 45.0;
    QVERIFY(massInside(rasterShape(blob, 200, 200), early.rect()) < whole * 0.97);

    // E. Stepped wiggle: held within a drawing (12 a second), a fresh one at the next.
    ShapeStyle wobbly = shapeStyleWith(ShapeKind::Ellipse, Qt::red, 0.0);
    wobbly.wiggleSize = 8.0;
    wobbly.wiggleDetail = 10.0;
    wobbly.wiggleStepRate = 12.0;
    QVERIFY(shapeTimeDrivenPaint(wobbly));
    QCOMPARE(rasterShape(wobbly, 100, 100, 1.0, 0.0), rasterShape(wobbly, 100, 100, 1.0, 0.07));
    QVERIFY(rasterShape(wobbly, 100, 100, 1.0, 0.0) != rasterShape(wobbly, 100, 100, 1.0, 0.09));

    // E. Uneven zig zag, redrawn 10 times a second.
    ShapeStyle bolt = shapeStyleWith(ShapeKind::Rectangle, Qt::red, 0.0);
    bolt.zigzagSize = 10.0;
    bolt.zigzagRidges = 12.0;
    const QImage even = rasterShape(bolt, 200, 60);
    bolt.zigzagJitter = 80.0;
    QVERIFY(!shapeTimeDrivenPaint(bolt));
    const QImage uneven = rasterShape(bolt, 200, 60);
    QVERIFY(even != uneven);
    bolt.zigzagStepRate = 10.0;
    QVERIFY(shapeTimeDrivenPaint(bolt));
    QCOMPARE(rasterShape(bolt, 200, 60, 1.0, 0.0), rasterShape(bolt, 200, 60, 1.0, 0.05));
    QVERIFY(rasterShape(bolt, 200, 60, 1.0, 0.0) != rasterShape(bolt, 200, 60, 1.0, 0.15));
}

// plan-vfx H (0.32): Merge Paths between the parts of a group, live; the bottom part is the base and its paint draws
// the result.
void SkiaTest::shapeGroupMergePaths()
{
    ShapeStyle style;
    style.layers.clear();
    style.partsRefWidth = 200.0;
    style.partsRefHeight = 200.0;
    ShapePart group;
    group.id = QStringLiteral("g1");
    group.group = true;
    group.children.push_back(rectPart(QStringLiteral("p1"), Qt::red, 40.0, 40.0));    // top: the hole
    group.children.push_back(rectPart(QStringLiteral("p2"), Qt::blue, 120.0, 120.0)); // bottom: the base
    style.parts.push_back(group);
    const QImage separate = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(separate, 200, 200).red(), 255);

    style.parts[0].mergeMode = 2.0; // subtract
    const QImage cut = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(cut, 200, 200).alpha(), 0);
    QCOMPARE(pixelAt(cut, 200 + 40, 200).blue(), 255);
    QCOMPARE(pixelAt(cut, 200 + 40, 200).red(), 0);

    style.parts[0].mergeMode = 3.0; // intersect: only the small square, in the base's blue
    const QImage both = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(both, 200, 200).blue(), 255);
    QCOMPARE(pixelAt(both, 200 + 40, 200).alpha(), 0);

    // An animated hole keeps cutting: the top part moves and the hole moves with it.
    style.parts[0].mergeMode = 2.0;
    style.parts[0].children[0].transform.x = 30.0;
    const QImage moved = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(moved, 200 + 30, 200).alpha(), 0);
    QCOMPARE(pixelAt(moved, 200 - 30, 200).blue(), 255);
}

// 0.32, cartoon VFX second round: a clipping group (the parts above show only inside the bottom one) and an inner
// tone measured per piece.
void SkiaTest::shapeClippingGroupAndToneByPiece()
{
    ShapeStyle style;
    style.layers.clear();
    style.partsRefWidth = 200.0;
    style.partsRefHeight = 200.0;
    ShapePart group;
    group.id = QStringLiteral("g1");
    group.group = true;
    group.clipChildren = true;
    group.children.push_back(rectPart(QStringLiteral("p1"), Qt::red, 160.0, 40.0));   // top: a band wider than the base
    ShapePart base = rectPart(QStringLiteral("p2"), Qt::blue, 80.0, 80.0);          // bottom: the base
    group.children.push_back(base);
    style.parts.push_back(group);
    const QImage clipped = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(clipped, 200, 200).red(), 255);         // the band inside the base
    QCOMPARE(pixelAt(clipped, 200 + 60, 200).alpha(), 0);    // the band outside the base: clipped away
    QCOMPARE(pixelAt(clipped, 200, 200 + 30).blue(), 255);   // the base itself
    style.parts[0].clipChildren = false;
    const QImage free = placed(skia::makeShapePainter(style, 200, 200, 1.0), 400, 400, 100);
    QCOMPARE(pixelAt(free, 200 + 60, 200).red(), 255);
    QCOMPARE(shapePartFromJson(shapePartToJson(group)).clipChildren, true);

    // Per piece: a big and a small disc in one outline (it spans its 0..100 box edge to edge), offset 25 % up; each
    // gets a band at its own bottom, as tall as a quarter of its own height.
    ShapeStyle two;
    two.kind = ShapeKind::Custom;
    two.customPath = QStringLiteral("M 0 20 C 0 8.95 13.43 0 30 0 C 46.57 0 60 8.95 60 20 C 60 31.05 46.57 40 30 40 "
                                    "C 13.43 40 0 31.05 0 20 Z M 80 90 C 80 84.48 84.48 80 90 80 C 95.52 80 100 84.48 "
                                    "100 90 C 100 95.52 95.52 100 90 100 C 84.48 100 80 95.52 80 90 Z");
    two.layers = {solidFillLayer(Qt::red)};
    TextShadingLayer tone = solidFillLayer(Qt::blue, QStringLiteral("tone"));
    tone.innerTone = true;
    tone.tonePerContour = true;
    tone.offsetY = -25.0;
    two.layers.append(tone);
    const QImage toned = placed(skia::makeShapePainter(two, 200, 200, 1.0), 400, 400, 100);
    // Big disc: centre (60, 40), 80 px tall → a 20 px band at its bottom.
    QVERIFY2(pixelAt(toned, 100 + 60, 100 + 72).blue() > 200, qPrintable(pixelAt(toned, 160, 172).name()));
    QVERIFY2(pixelAt(toned, 100 + 60, 100 + 20).red() > 200, qPrintable(pixelAt(toned, 160, 120).name()));
    // Small disc: centre (180, 180), 40 px tall → a 10 px band at its bottom, red above it.
    QVERIFY2(pixelAt(toned, 100 + 180, 100 + 196).blue() > 150, qPrintable(pixelAt(toned, 280, 296).name()));
    QVERIFY2(pixelAt(toned, 100 + 180, 100 + 172).red() > 200, qPrintable(pixelAt(toned, 280, 272).name()));
    QVERIFY(textShadingLayerFromJson(textShadingLayerToJson(tone)).tonePerContour);
}

void SkiaTest::shapePainterCacheKey()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Star, QColor(220, 40, 40));
    const auto a = skia::makeShapePainter(style, 100, 80, 1.0);
    const auto b = skia::makeShapePainter(style, 100, 80, 1.0);
    QVERIFY(a.painter->cacheKey() != 0);
    QCOMPARE(a.painter->cacheKey(), b.painter->cacheKey());
    QCOMPARE(a.rect, b.rect);

    QVERIFY(skia::makeShapePainter(style, 100, 80, 0.5).painter->cacheKey() != a.painter->cacheKey());
    QVERIFY(skia::makeShapePainter(style, 101, 80, 1.0).painter->cacheKey() != a.painter->cacheKey());
    style.points = 7;
    QVERIFY(skia::makeShapePainter(style, 100, 80, 1.0).painter->cacheKey() != a.painter->cacheKey());
    style.layers[0].paint.color = Qt::green;
    const quint64 green = skia::makeShapePainter(style, 100, 80, 1.0).painter->cacheKey();
    style.layers[1].dash = StrokeDash::Dash;
    const quint64 dashed = skia::makeShapePainter(style, 100, 80, 1.0).painter->cacheKey();
    QVERIFY(dashed != green);
    style.cornerRadius = 9.0;
    QVERIFY(skia::makeShapePainter(style, 100, 80, 1.0).painter->cacheKey() != dashed);

    // Anything time-varying redraws every frame instead of filling the GPU cache.
    ShapeStyle moving = style;
    moving.layers[0].paint.kind = TextPaintKind::Gradient;
    moving.layers[0].paint.gradient.offsetSpeed = 0.5;
    QCOMPARE(skia::makeShapePainter(moving, 100, 80, 1.0).painter->cacheKey(), quint64(0));
    ShapeStyle keyed = style;
    keyed.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(0, 2.0);
    keyed.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(secondsToUs(1.0), 9.0);
    QCOMPARE(skia::makeShapePainter(keyed, 100, 80, 1.0).painter->cacheKey(), quint64(0));
}

// Inside strokes never leave the layout rect; centred ones straddle it; outside ones sit wholly
// in the bleed ring. The bleed grows with the stroke's reach.
void SkiaTest::shapeStrokeAlignAndBleed()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Rectangle, QColor(220, 40, 40), 10.0);
    style.layers[0].enabled = false;
    const int w = 100;
    const int h = 80;

    style.layers[1].strokeAlign = StrokeAlign::Inside;
    const double insideBleed = skia::shapeBleedFor(style);
    QVERIFY(insideBleed < 4.0);
    {
        const skia::ShapePainterResult painted = skia::makeShapePainter(style, w, h, 1.0);
        const QImage image = skia::SkiaRuntime::rasterize(*painted.painter);
        const int bleed = qRound(-painted.rect.x());
        const QRect layout(bleed, bleed, w, h);
        const double inside = massInside(image, layout);
        const double total = coverageOf(image).mass;
        QVERIFY2(inside > 1500 && total - inside < 1.0, qPrintable(QStringLiteral("inside %1 total %2").arg(inside).arg(total)));
    }

    style.layers[1].strokeAlign = StrokeAlign::Outside;
    const double outsideBleed = skia::shapeBleedFor(style);
    QVERIFY(outsideBleed >= insideBleed + 10.0);
    {
        const skia::ShapePainterResult painted = skia::makeShapePainter(style, w, h, 1.0);
        const QImage image = skia::SkiaRuntime::rasterize(*painted.painter);
        const int bleed = qRound(-painted.rect.x());
        const QRect layout(bleed, bleed, w, h);
        const double inside = massInside(image, layout);
        const double total = coverageOf(image).mass;
        QVERIFY2(total > 1500 && inside < total * 0.05, qPrintable(QStringLiteral("inside %1 total %2").arg(inside).arg(total)));
    }

    style.layers[1].strokeAlign = StrokeAlign::Center;
    {
        const skia::ShapePainterResult painted = skia::makeShapePainter(style, w, h, 1.0);
        const QImage image = skia::SkiaRuntime::rasterize(*painted.painter);
        const int bleed = qRound(-painted.rect.x());
        const QRect layout(bleed, bleed, w, h);
        const double inside = massInside(image, layout);
        const double total = coverageOf(image).mass;
        QVERIFY2(inside > total * 0.35 && inside < total * 0.65, qPrintable(QStringLiteral("inside %1 total %2").arg(inside).arg(total)));
    }
}

// A triangle with rounded corners loses its three tips: less ink than the sharp one. A star
// rounds its inner corners too (which adds ink back), so there the raster merely has to change.
// An ellipse has no corners and is left alone.
void SkiaTest::shapeCornerRadiusRoundsAnyKind()
{
    ShapeStyle sharp = shapeStyleWith(ShapeKind::Triangle, QColor(220, 40, 40), 0.0);
    ShapeStyle rounded = sharp;
    rounded.cornerRadius = 20.0;
    const double sharpMass = coverageOf(rasterShape(sharp, 160, 160)).mass;
    const double roundedMass = coverageOf(rasterShape(rounded, 160, 160)).mass;
    QVERIFY2(roundedMass < sharpMass * 0.995 && roundedMass > sharpMass * 0.5,
             qPrintable(QStringLiteral("sharp %1 rounded %2").arg(sharpMass).arg(roundedMass)));

    ShapeStyle star = shapeStyleWith(ShapeKind::Star, QColor(220, 40, 40), 0.0);
    ShapeStyle starRounded = star;
    starRounded.cornerRadius = 20.0;
    QVERIFY(rasterShape(starRounded, 160, 160) != rasterShape(star, 160, 160));

    ShapeStyle circle = shapeStyleWith(ShapeKind::Ellipse, QColor(220, 40, 40), 0.0);
    ShapeStyle circleRounded = circle;
    circleRounded.cornerRadius = 20.0;
    QCOMPARE(coverageOf(rasterShape(circleRounded, 160, 160)).mass, coverageOf(rasterShape(circle, 160, 160)).mass);
}

// Trimming a stroke to its first half and dashing it both take ink away from the solid ring.
void SkiaTest::shapeTrimAndDashRemoveMass()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Ellipse, QColor(220, 40, 40), 6.0);
    style.layers[0].enabled = false;
    style.layers[1].strokeAlign = StrokeAlign::Center;
    const double full = coverageOf(rasterShape(style, 140, 140)).mass;

    ShapeStyle trimmed = style;
    trimmed.layers[1].trimEnd = 0.5;
    const double half = coverageOf(rasterShape(trimmed, 140, 140)).mass;
    QVERIFY2(half > full * 0.4 && half < full * 0.6, qPrintable(QStringLiteral("full %1 half %2").arg(full).arg(half)));

    ShapeStyle dashed = style;
    dashed.layers[1].dash = StrokeDash::Dash;
    const double dashedMass = coverageOf(rasterShape(dashed, 140, 140)).mass;
    // 4-on / 2-off, plus the round caps each dash grows: about five sixths of the ring.
    QVERIFY2(dashedMass > full * 0.5 && dashedMass < full * 0.9,
             qPrintable(QStringLiteral("full %1 dashed %2").arg(full).arg(dashedMass)));

    // Shifting the dash phase moves the runs without changing how much ink there is.
    ShapeStyle shifted = dashed;
    shifted.layers[1].dashOffset = 3.0;
    const QImage a = rasterShape(dashed, 140, 140);
    const QImage b = rasterShape(shifted, 140, 140);
    QVERIFY(a != b);
    QVERIFY(qAbs(coverageOf(b).mass - dashedMass) < dashedMass * 0.1);

    ShapeStyle sketchy = style;
    sketchy.layers[1].sketchLength = 6.0;
    sketchy.layers[1].sketchDeviation = 3.0;
    QVERIFY(rasterShape(sketchy, 140, 140) != rasterShape(style, 140, 140));
}

// A shadow layer behind the fill is the fill's silhouette pushed along its offset: the ink's
// centroid moves that way and the image carries black where the fill does not cover it.
void SkiaTest::shapeShadowOffsetsSilhouette()
{
    ShapeStyle plain = shapeStyleWith(ShapeKind::Rectangle, QColor(255, 0, 0), 0.0);
    ShapeStyle shadowed = plain;
    shadowed.layers.prepend(shadowLayer(Qt::black, 14.0, 10.0, 0.0, 1.0));
    const Coverage a = coverageOf(rasterShape(plain, 120, 90));
    const Coverage b = coverageOf(rasterShape(shadowed, 120, 90));
    QVERIFY2(b.mass > a.mass * 1.15, qPrintable(QStringLiteral("plain %1 shadowed %2").arg(a.mass).arg(b.mass)));
    QVERIFY(b.centroid.x() > a.centroid.x() + 2.0);
    QVERIFY(b.centroid.y() > a.centroid.y() + 1.0);
    QVERIFY(b.r < a.r);
}

// A keyframed stroke width resolves per frame through the compositor: the ring is thicker later.
void SkiaTest::keyframedShapeStrokeGrowsOverTime()
{
    ShapeStyle style = shapeStyleWith(ShapeKind::Ellipse, QColor(255, 0, 0), 2.0, Qt::green);
    style.layers[0].enabled = false;
    style.layers[1].strokeAlign = StrokeAlign::Inside;
    style.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(0, 2.0);
    style.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(secondsToUs(1.0), 20.0);
    const ShapeStyle early = style.resolvedAt(0);
    const ShapeStyle late = style.resolvedAt(secondsToUs(1.0));
    QCOMPARE(early.layers[1].width, 2.0);
    QCOMPARE(late.layers[1].width, 20.0);
    const double thin = coverageOf(rasterShape(early, 120, 100)).mass;
    const double thick = coverageOf(rasterShape(late, 120, 100)).mass;
    QVERIFY2(thick > thin * 3.0, qPrintable(QStringLiteral("thin %1 thick %2").arg(thin).arg(thick)));

    if (!GpuCompositor::isAvailable())
        QSKIP("GL unavailable");
    const Project project = shapeProject(style);
    FrameCompositor compositor;
    compositor.setProject(&project);
    auto greenPixels = [](const QImage &img) {
        int n = 0;
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x)
                if (qGreen(img.pixel(x, y)) > 150 && qRed(img.pixel(x, y)) < 100)
                    ++n;
        return n;
    };
    const int first = greenPixels(compositor.compositeAt(0));
    const int last = greenPixels(compositor.compositeAt(secondsToUs(1.0) - 1));
    QVERIFY2(first > 50 && last > first * 3, qPrintable(QStringLiteral("first %1 last %2").arg(first).arg(last)));
}

// A static shape paints once and is served from the GPU cache afterwards; the composited fill
// lands inside the clip's layout rect.
void SkiaTest::compositorDrawsShapeThroughSkia()
{
    if (!GpuCompositor::isAvailable())
        QSKIP("GL unavailable");

    ShapeStyle style = shapeStyleWith(ShapeKind::Heart, QColor(200, 30, 90), 4.0, Qt::white);
    const Project project = shapeProject(style);
    FrameCompositor compositor;
    compositor.setProject(&project);

    auto paints = [] {
        quint64 n = 0;
        gl::runtime().exec([&] {
            if (auto *sk = skia::SkiaRuntime::acquire(gl::runtime()))
                n = sk->stats().paints;
        });
        return n;
    };

    const quint64 before = paints();
    const QImage frame = compositor.compositeAt(0);
    QCOMPARE(paints(), before + 1);
    // Same painter key: the second frame comes from the GPU cache, not a repaint.
    QVERIFY(!compositor.compositeAt(0).isNull());
    QCOMPARE(paints(), before + 1);

    int inside = 0, outside = 0;
    for (int y = 0; y < frame.height(); ++y) {
        for (int x = 0; x < frame.width(); ++x) {
            if (!near(frame.pixel(x, y) | 0xff000000u, qRgb(200, 30, 90), 12))
                continue;
            if (QRect(20, 10, 120, 100).contains(x, y))
                ++inside;
            else
                ++outside;
        }
    }
    QVERIFY2(inside > 500 && outside == 0, qPrintable(QStringLiteral("inside %1 outside %2").arg(inside).arg(outside)));
}

namespace {

// Lit-pixel bounding box, count and alpha-weighted mean colour of a straight-alpha image.
struct Ink
{
    QRect bbox;
    int count = 0;
    double r = 0, g = 0, b = 0;
};

Ink inkOf(const QImage &image)
{
    Ink ink;
    int minX = image.width(), minY = image.height(), maxX = -1, maxY = -1;
    double mass = 0;
    // ARGB32 is the order QRgb/qRed/qGreen/qBlue assume: reading an RGBA8888 image as QRgb swaps
    // red and blue, and a pure red came out as (r 0 g 0 b 255).
    const QImage img = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        const QRgb *row = reinterpret_cast<const QRgb *>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            const int a = qAlpha(row[x]);
            if (a < 16)
                continue;
            ++ink.count;
            minX = qMin(minX, x);
            minY = qMin(minY, y);
            maxX = qMax(maxX, x);
            maxY = qMax(maxY, y);
            mass += a;
            ink.r += qRed(row[x]) * a;
            ink.g += qGreen(row[x]) * a;
            ink.b += qBlue(row[x]) * a;
        }
    }
    if (ink.count > 0) {
        ink.bbox = QRect(QPoint(minX, minY), QPoint(maxX, maxY));
        ink.r /= mass;
        ink.g /= mass;
        ink.b /= mass;
    }
    return ink;
}

QString describe(const Ink &a, const Ink &b)
{
    return QStringLiteral("qt n=%1 bbox=%2,%3 %4x%5 rgb=(%6,%7,%8) | skia n=%9 bbox=%10,%11 %12x%13 rgb=(%14,%15,%16)")
        .arg(a.count).arg(a.bbox.x()).arg(a.bbox.y()).arg(a.bbox.width()).arg(a.bbox.height())
        .arg(qRound(a.r)).arg(qRound(a.g)).arg(qRound(a.b))
        .arg(b.count).arg(b.bbox.x()).arg(b.bbox.y()).arg(b.bbox.width()).arg(b.bbox.height())
        .arg(qRound(b.r)).arg(qRound(b.g)).arg(qRound(b.b));
}

// Tolerances are wide enough for two antialiasers and a gaussian standing in for a triple box
// blur, and narrow enough that a missing outline, a shifted block or a wrong colour fails.
bool inkClose(const Ink &a, const Ink &b, QString *why)
{
    *why = describe(a, b);
    if (a.count == 0 || b.count == 0)
        return a.count == b.count;
    const QRect da = a.bbox;
    const QRect db = b.bbox;
    if (qAbs(da.left() - db.left()) > 3 || qAbs(da.top() - db.top()) > 3
        || qAbs(da.right() - db.right()) > 3 || qAbs(da.bottom() - db.bottom()) > 3)
        return false;
    if (qAbs(a.count - b.count) > qMax(40, int(a.count * 0.12)))
        return false;
    return qAbs(a.r - b.r) <= 16 && qAbs(a.g - b.g) <= 16 && qAbs(a.b - b.b) <= 16;
}

Clip textClip(const TextStyle &style, const QString &text)
{
    Clip clip;
    clip.type = ClipType::Text;
    clip.textContent = text;
    clip.textStyle = style;
    return clip;
}

QImage skiaText(const Clip &clip, const QString &text, const QRectF &rect, double scale, int word,
                QRectF *outRect)
{
    const skia::TextPainterResult painted = skia::makeTextPainter(clip, text, rect, scale, word);
    if (outRect)
        *outRect = painted.rect;
    return painted.painter ? skia::SkiaRuntime::rasterize(*painted.painter) : QImage();
}

} // namespace

void SkiaTest::textPainterCacheKeys()
{
    TextStyle style;
    style.pixelSize = 40;
    const Clip clip = textClip(style, QStringLiteral("cache me"));
    const QRectF layout(0, 0, 300, 100);
    const auto a = skia::makeTextPainter(clip, QStringLiteral("cache me"), layout, 1.0);
    const auto b = skia::makeTextPainter(clip, QStringLiteral("cache me"), layout, 1.0);
    QVERIFY(a.painter && b.painter);
    QVERIFY(a.painter->cacheKey() != 0);
    QCOMPARE(a.painter->cacheKey(), b.painter->cacheKey());
    QVERIFY(skia::makeTextPainter(clip, QStringLiteral("cache you"), layout, 1.0).painter->cacheKey() != a.painter->cacheKey());
    QVERIFY(skia::makeTextPainter(clip, QStringLiteral("cache me"), layout, 0.5).painter->cacheKey() != a.painter->cacheKey());
    QVERIFY(skia::makeTextPainter(clip, QStringLiteral("cache me"), layout, 1.0, 0).painter->cacheKey() != a.painter->cacheKey());
    Clip other = clip;
    setSolidFill(other.textStyle, Qt::red);
    QVERIFY(skia::makeTextPainter(other, QStringLiteral("cache me"), layout, 1.0).painter->cacheKey() != a.painter->cacheKey());
    // A moving gradient is time-driven: never cached.
    Clip flowing = clip;
    TextShadingLayer *fill = firstTextLayerOfKind(flowing.textStyle.layers, TextLayerKind::Fill, false);
    fill->paint.kind = TextPaintKind::Gradient;
    fill->paint.gradient.offsetSpeed = 0.5;
    QCOMPARE(skia::makeTextPainter(flowing, QStringLiteral("cache me"), layout, 1.0).painter->cacheKey(), quint64(0));
}

// A keyframed pixelSize is baked per frame: the painter stops caching and the rendered block is
// taller later in the clip.
void SkiaTest::keyframedTextGrowsOverTime()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    Clip clip;
    clip.type = ClipType::Text;
    clip.textContent = QStringLiteral("Grow");
    clip.textStyle.pixelSize = 24;
    setSolidFill(clip.textStyle, QColor(255, 0, 0));
    clip.textStyle.keyframes[QStringLiteral("pixelSize")].setKeyframe(0, 24.0);
    clip.textStyle.keyframes[QStringLiteral("pixelSize")].setKeyframe(secondsToUs(2.0), 72.0);
    const QRectF layout(0, 0, 400, 160);

    clip.timelineDuration = secondsToUs(3.0);
    const skia::TextPainterResult a = skia::makeTextPainter(clip, clip.textContent, layout, 1.0, -1, 0);
    const skia::TextPainterResult b = skia::makeTextPainter(clip, clip.textContent, layout, 1.0, -1, secondsToUs(2.0));
    QVERIFY(a.painter && b.painter);
    QCOMPARE(a.painter->cacheKey(), quint64(0));
    QCOMPARE(b.painter->cacheKey(), quint64(0));
    const Ink small = inkOf(skia::SkiaRuntime::rasterize(*a.painter));
    const Ink big = inkOf(skia::SkiaRuntime::rasterize(*b.painter));
    QVERIFY2(big.bbox.height() > small.bbox.height() * 2, qPrintable(describe(small, big)));

    if (!GpuCompositor::isAvailable())
        QSKIP("GL unavailable");
    Project project;
    project.setResolution(400, 160);
    project.tracks().clear();
    project.tracks().append(Track{.type = TrackType::Text});
    clip.id = QStringLiteral("g");
    clip.timelineStart = 0;
    clip.timelineDuration = secondsToUs(3.0);
    clip.transformX.setKeyframe(0, 0.0);
    clip.transformY.setKeyframe(0, 0.0);
    clip.transformW.setKeyframe(0, 400.0);
    clip.transformH.setKeyframe(0, 160.0);
    project.tracks()[0].clips.append(clip);
    FrameCompositor compositor;
    compositor.setProject(&project);
    auto redHeight = [](const QImage &img) {
        int minY = img.height(), maxY = -1;
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x)
                if (qRed(img.pixel(x, y)) > 150 && qGreen(img.pixel(x, y)) < 100) {
                    minY = qMin(minY, y);
                    maxY = qMax(maxY, y);
                }
        return maxY - minY;
    };
    const int early = redHeight(compositor.compositeAt(0));
    const int late = redHeight(compositor.compositeAt(secondsToUs(2.0)));
    QVERIFY2(early > 5 && late > early * 2, qPrintable(QStringLiteral("early %1 late %2").arg(early).arg(late)));
}

// A top→bottom gradient from red to blue: the upper rows of ink are red, the lower rows blue, and
// the solid-fill raster of the same style stays all red.
void SkiaTest::gradientFillSweepsTheBlock()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 90;
    TextShadingLayer *gradientFill = firstTextLayerOfKind(style.layers, TextLayerKind::Fill, false);
    gradientFill->paint.kind = TextPaintKind::Gradient;
    gradientFill->paint.gradient.stops = {{0.0, QColor(255, 0, 0)}, {1.0, QColor(0, 0, 255)}};
    gradientFill->paint.gradient.angle = 90.0;
    const QString text = QStringLiteral("HIGH");
    const Clip clip = textClip(style, text);
    const QRectF layout(0, 0, 400, 140);
    const QImage image = skiaText(clip, text, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    QVERIFY(!image.isNull());
    const Ink ink = inkOf(image);
    QVERIFY(ink.count > 500);
    auto meanOf = [&](int y0, int y1) {
        double r = 0, b = 0, n = 0;
        for (int y = y0; y < y1; ++y)
            for (int x = 0; x < image.width(); ++x) {
                const QRgb p = image.pixel(x, y);
                if (qAlpha(p) < 200)
                    continue;
                r += qRed(p);
                b += qBlue(p);
                n += 1;
            }
        return QPointF(n > 0 ? r / n : 0, n > 0 ? b / n : 0);
    };
    const int mid = ink.bbox.center().y();
    const QPointF top = meanOf(ink.bbox.top(), ink.bbox.top() + (mid - ink.bbox.top()) / 2);
    const QPointF bottom = meanOf(mid + (ink.bbox.bottom() - mid) / 2, ink.bbox.bottom() + 1);
    QVERIFY2(top.x() > 150 && top.y() < 110, qPrintable(QStringLiteral("top r=%1 b=%2").arg(top.x()).arg(top.y())));
    QVERIFY2(bottom.y() > 150 && bottom.x() < 110, qPrintable(QStringLiteral("bottom r=%1 b=%2").arg(bottom.x()).arg(bottom.y())));

    // The image size and placement are unchanged by the fill, so the layer still lands where the
    // solid block would.
    Clip solid = clip;
    setSolidFill(solid.textStyle, QColor(255, 0, 0));
    const QImage plain = skiaText(solid, text, layout, 1.0, -1, nullptr);
    QCOMPARE(image.size(), plain.size());
    QString why;
    Ink a = inkOf(plain);
    Ink b = ink;
    a.r = a.g = a.b = b.r = b.g = b.b = 0; // colour deliberately differs
    QVERIFY2(inkClose(a, b, &why), qPrintable(why));
}

// A bent line rises above where the straight one sits, keeps every glyph, and reserves the rise
// in the bleed so nothing is clipped.
void SkiaTest::pathBendArchesTheLine()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 40;
    setSolidFill(style, Qt::white);
    style.wordWrap = false;
    const QString text = QStringLiteral("curve this line");
    const QRectF layout(0, 0, 420, 120);
    const Clip flat = textClip(style, text);
    QRectF flatRect;
    const Ink straight = inkOf(skiaText(flat, text, layout, 1.0, -1, &flatRect));

    Clip bent = flat;
    bent.textStyle.pathBend = 60.0;
    QRectF bentRect;
    const QImage bentImage = skiaText(bent, text, layout, 1.0, -1, &bentRect);
    const Ink arched = inkOf(bentImage);
    QVERIFY(arched.count > straight.count * 0.8);
    // The bleed grew by the rise (|60|/100 × 2 em = 48 px), on every side.
    QVERIFY2(bentRect.top() < flatRect.top() - 40, qPrintable(QStringLiteral("%1 vs %2").arg(bentRect.top()).arg(flatRect.top())));
    // The middle of the line is higher than its ends: sample the ink's top edge per column.
    auto topAt = [&](int x0, int x1) {
        int top = bentImage.height();
        for (int x = x0; x < x1; ++x)
            for (int y = 0; y < bentImage.height(); ++y)
                if (qAlpha(bentImage.pixel(x, y)) > 60) {
                    top = qMin(top, y);
                    break;
                }
        return top;
    };
    const int leftTop = topAt(arched.bbox.left(), arched.bbox.left() + 30);
    const int midTop = topAt(arched.bbox.center().x() - 15, arched.bbox.center().x() + 15);
    const int rightTop = topAt(arched.bbox.right() - 30, arched.bbox.right() + 1);
    QVERIFY2(midTop < leftTop - 15 && midTop < rightTop - 15,
             qPrintable(QStringLiteral("left %1 mid %2 right %3").arg(leftTop).arg(midTop).arg(rightTop)));
    QVERIFY(arched.bbox.top() >= 1 && arched.bbox.bottom() < bentImage.height() - 1);

    // A downward bend mirrors it; a multi-line block ignores the bend.
    bent.textStyle.pathBend = -60.0;
    const Ink dipped = inkOf(skiaText(bent, text, layout, 1.0, -1, nullptr));
    QVERIFY(qAbs(dipped.count - arched.count) < arched.count * 0.15);
    Clip wrapped = bent;
    wrapped.textStyle.wordWrap = true;
    const QString two = QStringLiteral("first line\nsecond line");
    const Ink multi = inkOf(skiaText(wrapped, two, layout, 1.0, -1, nullptr));
    Clip wrappedFlat = wrapped;
    wrappedFlat.textStyle.pathBend = 0.0;
    QRectF r1, r2;
    skiaText(wrapped, two, layout, 1.0, -1, &r1);
    const Ink multiFlat = inkOf(skiaText(wrappedFlat, two, layout, 1.0, -1, &r2));
    QVERIFY(multi.count > 0);
    // Same glyphs at the same relative place (the bleed differs, so compare bbox size).
    QVERIFY(qAbs(multi.bbox.height() - multiFlat.bbox.height()) <= 2);
}

// With the emoji-font addon, an outlined block draws a tinted ring around every colour emoji and
// the shadow pass carries its silhouette.
void SkiaTest::emojiOutlineDrawsARing()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    reloadEmojiCatalog({QString::fromUtf8(DRIFT_TEST_EMOJI_FONT_DIR)});
    if (emojiFontFamily().isEmpty())
        QSKIP("No emoji font available");
    TextStyle style;
    style.pixelSize = 72;
    setSolidFill(style, Qt::white);
    const QString text = QString::fromUtf8("\xF0\x9F\x98\x80");
    const QRectF layout(0, 0, 200, 120);
    const Ink plain = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    QVERIFY(plain.count > 300);

    style.layers = {strokeLayer(6.0, QColor(0, 255, 0)), solidFillLayer(Qt::white)};
    const QImage ringed = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    const Ink ring = inkOf(ringed);
    QVERIFY2(ring.count > plain.count * 1.25, qPrintable(describe(plain, ring)));
    QVERIFY(ring.bbox.width() >= plain.bbox.width() + 8);
    // Just outside the emoji's own edge the ring is the outline colour.
    int green = 0;
    for (int x = ring.bbox.left(); x < ring.bbox.left() + 4; ++x)
        for (int y = ring.bbox.top(); y <= ring.bbox.bottom(); ++y) {
            const QRgb p = ringed.pixel(x, y);
            if (qAlpha(p) > 100 && qGreen(p) > 180 && qRed(p) < 80)
                ++green;
        }
    QVERIFY2(green > 5, qPrintable(QString::number(green)));

    style.layers = {shadowLayer(QColor(0, 0, 255), 14.0, 0.0, 0.0, 1.0), solidFillLayer(Qt::white)};
    const QImage shadowed = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    const Ink shade = inkOf(shadowed);
    QVERIFY2(shade.bbox.right() >= plain.bbox.right() + 10, qPrintable(describe(plain, shade)));
    int blue = 0;
    for (int x = shade.bbox.right() - 6; x <= shade.bbox.right(); ++x)
        for (int y = shade.bbox.top(); y <= shade.bbox.bottom(); ++y) {
            const QRgb p = shadowed.pixel(x, y);
            if (qAlpha(p) > 100 && qBlue(p) > 180 && qRed(p) < 80)
                ++blue;
        }
    QVERIFY2(blue > 5, qPrintable(QString::number(blue)));
}

// With no emoji addon the colour glyphs come from the system font through fallback, which is
// what every fresh install sees.
void SkiaTest::systemEmojiFallbackDraws()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    reloadEmojiCatalog({QDir::tempPath() + QStringLiteral("/drift-no-emoji-font")});
    TextStyle style;
    style.pixelSize = 72;
    setSolidFill(style, Qt::white);
    const QString text = QString::fromUtf8("\xF0\x9F\x98\x80");
    const QRectF layout(0, 0, 200, 120);
    const QImage img = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr)
                           .convertToFormat(QImage::Format_RGBA8888);
    int coloured = 0;
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x) {
            const QRgb p = img.pixel(x, y);
            if (qAlpha(p) > 100 && qAbs(qRed(p) - qBlue(p)) > 40)
                ++coloured;
        }
    const text::TextLayoutResult laid =
        text::layoutStyledText(text, style, 1.0, 200.0, 120.0, -1, text::WordSplit::Whole);
    if (text::unresolvedGlyphs(*laid.paragraph) > 0)
        QSKIP("No system emoji font");
    QVERIFY2(coloured > 300, qPrintable(QStringLiteral("%1 coloured px, %2 pieces, colour %3")
                                            .arg(coloured).arg(laid.words.size())
                                            .arg(!laid.words.isEmpty() && laid.words.first().colour)));
}


namespace {

// The probes PrimitiveProbe is checked against, shared by the CPU and GPU paths.
void checkPrimitives(const QImage &img, const char *path)
{
    const auto at = [&](int x, int y) { return img.pixel(x, y); };
    const auto info = [&](int x, int y) {
        return qPrintable(QStringLiteral("%1 (%2,%3) = %4").arg(QLatin1String(path)).arg(x).arg(y)
                              .arg(QString::number(at(x, y), 16)));
    };
    // A: the SkSL shader tinted its white child green.
    QVERIFY2(qGreen(at(40, 40)) > 200 && qRed(at(40, 40)) < 20 && qAlpha(at(40, 40)) > 200, info(40, 40));
    // B: the shader mask ramps alpha from opaque on the left to clear on the right.
    QVERIFY2(qAlpha(at(93, 40)) > 200, info(93, 40));
    QVERIFY2(qAlpha(at(147, 40)) < 70, info(147, 40));
    QVERIFY2(qAlpha(at(93, 40)) > qAlpha(at(120, 40)) && qAlpha(at(120, 40)) > qAlpha(at(147, 40)), info(120, 40));
    // C: the trim kept only the first half of the stroke.
    QVERIFY2(qAlpha(at(180, 40)) > 200 && qBlue(at(180, 40)) > 200, info(180, 40));
    QVERIFY2(qAlpha(at(220, 40)) < 16, info(220, 40));
    // D: an outer blur is hollow inside the rect and glows just outside it.
    QVERIFY2(qAlpha(at(280, 40)) < 16, info(280, 40));
    QVERIFY2(qAlpha(at(257, 40)) > 10, info(257, 40));
    // E: OKLab red→blue passes through a purple, not a dark desaturated grey.
    QVERIFY2(qRed(at(40, 7)) > 60 && qBlue(at(40, 7)) > 60, info(40, 7));
}

} // namespace

void SkiaTest::textPrimitivesRender()
{
    const QImage cpu = skia::SkiaRuntime::rasterize(PrimitiveProbe()).convertToFormat(QImage::Format_RGBA8888);
    QCOMPARE(cpu.size(), QSize(320, 80));
    checkPrimitives(cpu, "cpu");
    // F is a probe, not a contract: Skia documents saveLayer as ignoring the paint's mask filter.
    qInfo("saveLayer mask filter honoured on CPU: %s (alpha right edge %d)",
          qAlpha(cpu.pixel(147, 70)) < 70 ? "yes" : "no", qAlpha(cpu.pixel(147, 70)));

    // Text on a path: the contour measure of an arc places the midpoint at the apex, tangent flat.
    SkPathBuilder pb;
    pb.addArc(SkRect::MakeXYWH(0, 0, 100, 100), 180, 180);
    SkContourMeasureIter iter(pb.detach(), false);
    sk_sp<SkContourMeasure> arc = iter.next();
    QVERIFY(arc);
    SkMatrix m;
    QVERIFY(arc->getMatrix(arc->length() / 2, &m));
    QVERIFY2(qAbs(m.getTranslateX() - 50.0f) < 1.0f && qAbs(m.getTranslateY()) < 1.0f,
             qPrintable(QStringLiteral("%1,%2").arg(m.getTranslateX()).arg(m.getTranslateY())));
    QVERIFY(qAbs(qAbs(m.getScaleX()) - 1.0f) < 0.05f && qAbs(m.getSkewY()) < 0.05f);

    if (!GpuEffectExecutor::instance().isAvailable())
        QSKIP("GL unavailable");
    QImage gpu;
    gl::runtime().exec([&] {
        gl::GlRuntime &rt = gl::runtime();
        auto *sk = skia::SkiaRuntime::acquire(rt);
        QVERIFY(sk);
        gl::GlTarget target = sk->paintToTarget(rt, rt.functions(), PrimitiveProbe());
        QVERIFY(target.isValid());
        gpu = readStraight(rt.functions(), target);
        rt.releaseTarget(std::move(target));
    });
    QCOMPARE(gpu.size(), QSize(320, 80));
    checkPrimitives(gpu, "gpu");
    qInfo("saveLayer mask filter honoured on GPU: %s (alpha right edge %d)",
          qAlpha(gpu.pixel(147, 70)) < 70 ? "yes" : "no", qAlpha(gpu.pixel(147, 70)));
}


namespace {

QImage skiaTextAt(const Clip &clip, const QString &text, const QRectF &rect, double scale, TimeUs clipTimeUs,
                  QRectF *outRect = nullptr, quint64 *key = nullptr)
{
    const skia::TextPainterResult painted = skia::makeTextPainter(clip, text, rect, scale, -1, clipTimeUs);
    if (outRect)
        *outRect = painted.rect;
    if (key)
        *key = painted.painter ? painted.painter->cacheKey() : 0;
    return painted.painter ? skia::SkiaRuntime::rasterize(*painted.painter) : QImage();
}

double centroidY(const QImage &image)
{
    double sum = 0, mass = 0;
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x) {
            const int a = qAlpha(image.pixel(x, y));
            sum += a * y;
            mass += a;
        }
    return mass > 0 ? sum / mass : 0.0;
}

double centroidXOf(const QImage &image, const std::function<bool(QRgb)> &pick)
{
    double sum = 0, n = 0;
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            if (pick(image.pixel(x, y))) {
                sum += x;
                n += 1;
            }
    return n > 0 ? sum / n : -1.0;
}

Clip animatedClip(const TextStyle &style, const QString &text, TimeUs durationUs = secondsToUs(2.0))
{
    Clip clip = textClip(style, text);
    clip.timelineDuration = durationUs;
    return clip;
}

} // namespace

// A staggered character reveal shows more glyphs as time goes on; a word rise starts below its
// resting place and settles.
void SkiaTest::fragmentAnimationRendersPerCharacter()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 48;
    style.animation.in = legacyTextAnimationSlot(QStringLiteral("typewriter"), 0, QStringLiteral("linear"),
                                                 QStringLiteral("character"), 100000, QStringLiteral("forward"));
    const QString text = QStringLiteral("abcdef");
    const QRectF layout(0, 0, 400, 120);
    const Clip clip = animatedClip(style, text);
    const int atStart = inkOf(skiaTextAt(clip, text, layout, 1.0, 0)).count;
    const int atQuarter = inkOf(skiaTextAt(clip, text, layout, 1.0, 250000)).count;
    const int atEnd = inkOf(skiaTextAt(clip, text, layout, 1.0, secondsToUs(1.5))).count;
    QVERIFY2(atStart > 0 && atStart < atQuarter && atQuarter < atEnd,
             qPrintable(QStringLiteral("%1 %2 %3").arg(atStart).arg(atQuarter).arg(atEnd)));

    TextStyle rise = style;
    rise.animation.in = legacyTextAnimationSlot(QStringLiteral("rise"), 400000, QStringLiteral("linear"),
                                                QStringLiteral("word"), 200000, QStringLiteral("forward"));
    const Clip rising = animatedClip(rise, QStringLiteral("one two"));
    const QImage early = skiaTextAt(rising, QStringLiteral("one two"), layout, 1.0, 100000);
    const QImage settled = skiaTextAt(rising, QStringLiteral("one two"), layout, 1.0, secondsToUs(1.5));
    QVERIFY(inkOf(early).count > 0);
    QVERIFY2(centroidY(early) > centroidY(settled) + 5.0,
             qPrintable(QStringLiteral("%1 vs %2").arg(centroidY(early)).arg(centroidY(settled))));
    // Per-fragment motion changes the pixels, not the layer: both frames are the same image size.
    QCOMPARE(early.size(), settled.size());
}

// The painter's image is sized for the whole animation up front, so its rect never moves while
// the animation plays, and the held pose is cached while the moving frames are not.
void SkiaTest::bleedIsTimeInvariant()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 48;
    style.animation.in = legacyTextAnimationSlot(QStringLiteral("rise"), 400000, QStringLiteral("easeOut"),
                                                 QStringLiteral("word"), 100000, QStringLiteral("forward"));
    const QString text = QStringLiteral("hold still");
    const QRectF layout(0, 0, 400, 120);
    const Clip clip = animatedClip(style, text, secondsToUs(3.0));
    QRectF r0, r1, r2;
    quint64 k0 = 0, k1 = 0, k2 = 0;
    const QImage a = skiaTextAt(clip, text, layout, 1.0, 0, &r0, &k0);
    const QImage b = skiaTextAt(clip, text, layout, 1.0, 200000, &r1, &k1);
    const QImage c = skiaTextAt(clip, text, layout, 1.0, secondsToUs(2.0), &r2, &k2);
    QCOMPARE(r0, r1);
    QCOMPARE(r1, r2);
    QCOMPARE(a.size(), c.size());
    QCOMPARE(k0, quint64(0));
    QCOMPARE(k1, quint64(0));
    QVERIFY(k2 != 0);
    // The rise reserved room: the image is taller than the plain block's.
    Clip plain = clip;
    plain.textStyle.animation = TextAnimationSet{};
    QRectF plainRect;
    skiaTextAt(plain, text, layout, 1.0, 0, &plainRect);
    QVERIFY2(r0.height() > plainRect.height() + 10, qPrintable(QStringLiteral("%1 vs %2").arg(r0.height()).arg(plainRect.height())));
}

// A soft shadow's gaussian runs to three sigma (sigma ~ blur): a margin of two left its cut edge as
// a hard line across the picture (a big title with a 111 px shadow over sky, reel 7).
void SkiaTest::softShadowFitsInsideTheBleed()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 200;
    style.layers = {shadowLayer(QColor(0, 0, 0), 0.0, 0.0, 40.0, 1.0), solidFillLayer(Qt::white)};
    const QString text = QStringLiteral("HELLO");
    const QImage image = skiaText(textClip(style, text), text, QRectF(0, 0, 700, 260), 1.0, -1, nullptr)
                             .convertToFormat(QImage::Format_ARGB32);
    QVERIFY(!image.isNull());
    int edge = 0;
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            if (x == 0 || y == 0 || x == image.width() - 1 || y == image.height() - 1)
                edge = qMax(edge, qAlpha(image.pixel(x, y)));
    QVERIFY2(edge <= 2, qPrintable(QStringLiteral("alpha %1 on the image's edge").arg(edge)));
}

// An offset shadow layer under a white fill shows its colour on the far edge; a stroke layer
// adds ink around every glyph.
void SkiaTest::shadingLayersCompositeInOrder()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 64;
    const QString text = QStringLiteral("HELLO");
    const QRectF layout(0, 0, 400, 120);
    const Ink plain = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    QVERIFY(plain.count > 500);

    style.layers = {shadowLayer(QColor(0, 0, 255), 14.0, 0.0, 0.0, 1.0), solidFillLayer(Qt::white)};
    const QImage shadowed = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    const Ink shade = inkOf(shadowed);
    QVERIFY2(shade.bbox.right() >= plain.bbox.right() + 10, qPrintable(describe(plain, shade)));
    int blue = 0;
    for (int x = shade.bbox.right() - 6; x <= shade.bbox.right(); ++x)
        for (int y = shade.bbox.top(); y <= shade.bbox.bottom(); ++y) {
            const QRgb p = shadowed.pixel(x, y);
            if (qAlpha(p) > 100 && qBlue(p) > 180 && qRed(p) < 80)
                ++blue;
        }
    QVERIFY2(blue > 5, qPrintable(QString::number(blue)));

    style.layers = {strokeLayer(6.0, QColor(0, 255, 0)), solidFillLayer(Qt::white)};
    const Ink stroked = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    QVERIFY2(stroked.count > plain.count * 1.2, qPrintable(describe(plain, stroked)));
    QVERIFY(stroked.bbox.width() >= plain.bbox.width() + 8);

    // Layer order matters: the same stroke on top of the fill covers it (green-heavy ink).
    style.layers = {solidFillLayer(Qt::white), strokeLayer(6.0, QColor(0, 255, 0))};
    const Ink over = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    QVERIFY2(over.r < stroked.r - 20 && over.b < stroked.b - 20, qPrintable(describe(stroked, over)));

    // A hollow (knockout) fill leaves only the stroke.
    TextShadingLayer hollow = solidFillLayer(Qt::white);
    hollow.knockout = true;
    style.layers = {strokeLayer(6.0, QColor(0, 255, 0)), hollow};
    const Ink hollowed = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    QVERIFY2(hollowed.count < stroked.count * 0.8 && hollowed.count > 0, qPrintable(describe(stroked, hollowed)));

    // An Inside stroke under an opaque fill (where new strokes go) still shows, and stays inside
    // the glyph: red ink along the edges, no wider than the plain text (auditoría D2).
    TextShadingLayer inside = strokeLayer(5.0, QColor(255, 0, 0));
    inside.strokeAlign = StrokeAlign::Inside;
    style.layers = {inside, solidFillLayer(Qt::white)};
    const QImage insideImage = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr)
                                   .convertToFormat(QImage::Format_RGBA8888);
    const Ink insideInk = inkOf(insideImage);
    int red = 0;
    for (int y = 0; y < insideImage.height(); ++y)
        for (int x = 0; x < insideImage.width(); ++x) {
            const QRgb px = insideImage.pixel(x, y);
            if (qAlpha(px) > 200 && qRed(px) > 200 && qGreen(px) < 80 && qBlue(px) < 80)
                ++red;
        }
    QVERIFY2(red > plain.count / 10, qPrintable(QString::number(red)));
    QVERIFY2(insideInk.bbox.width() <= plain.bbox.width() + 2, qPrintable(describe(plain, insideInk)));
}

// The cached layout's ink bounds (what the box and a block gradient size to) follow the stroke
// width: the same text with a thicker stroke must not reuse the thinner one's bounds (D5).
void SkiaTest::inkBoundsFollowTheStrokeWidth()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle thin;
    thin.fontFamily = QStringLiteral("Inter");
    thin.pixelSize = 64;
    thin.layers = {strokeLayer(2.0, Qt::black), solidFillLayer(Qt::white)};
    TextStyle thick = thin;
    thick.layers = {strokeLayer(12.0, Qt::black), solidFillLayer(Qt::white)};
    const QString sample = QStringLiteral("Caja");
    const auto a = text::fragmentsFor(sample, thin, 400.0, 120.0, 1.0, -1, text::WordSplit::Whole);
    const auto b = text::fragmentsFor(sample, thick, 400.0, 120.0, 1.0, -1, text::WordSplit::Whole);
    QVERIFY(a && b);
    QVERIFY2(b->ink.width() >= a->ink.width() + 15.0,
             qPrintable(QStringLiteral("%1 vs %2").arg(a->ink.width()).arg(b->ink.width())));
}

// Justify fills the wrapped lines to the box, word spacing widens a line, and the strike adds ink
// across the letters (0.22.1).
void SkiaTest::justifyWordSpacingAndStrike()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 40;
    style.align = TextAlign::Left;
    const QString sample = QStringLiteral("uno dos tres cuatro cinco seis siete ocho nueve diez");
    const double box = 360.0;
    const auto left = text::fragmentsFor(sample, style, box, 400.0, 1.0, -1, text::WordSplit::Whole);
    style.align = TextAlign::Justify;
    const auto justified = text::fragmentsFor(sample, style, box, 400.0, 1.0, -1, text::WordSplit::Whole);
    QVERIFY(left && justified);
    // The first line's last word ends at the box's right edge once justified.
    double leftEnd = 0.0, justifiedEnd = 0.0;
    for (const text::StyledWord &w : left->frags)
        if (w.line == 0)
            leftEnd = qMax(leftEnd, w.cellRect.right());
    for (const text::StyledWord &w : justified->frags)
        if (w.line == 0)
            justifiedEnd = qMax(justifiedEnd, w.cellRect.right());
    QVERIFY2(justifiedEnd > leftEnd + 2.0 && qAbs(justifiedEnd - box) < 4.0,
             qPrintable(QStringLiteral("%1 %2").arg(leftEnd).arg(justifiedEnd)));
    QCOMPARE(textAlignFromString(textAlignToString(TextAlign::Justify)), TextAlign::Justify);

    // Word spacing on one line widens it.
    TextStyle spaced;
    spaced.fontFamily = QStringLiteral("Inter");
    spaced.pixelSize = 40;
    spaced.wordWrap = false;
    const auto plain = text::fragmentsFor(QStringLiteral("a b c"), spaced, 1000.0, 200.0, 1.0, -1, text::WordSplit::Whole);
    spaced.wordSpacing = 30.0;
    const auto wide = text::fragmentsFor(QStringLiteral("a b c"), spaced, 1000.0, 200.0, 1.0, -1, text::WordSplit::Whole);
    QVERIFY2(wide->ink.width() >= plain->ink.width() + 50.0,
             qPrintable(QStringLiteral("%1 vs %2").arg(plain->ink.width()).arg(wide->ink.width())));

    // The strike line adds ink across the letters.
    TextStyle struck;
    struck.fontFamily = QStringLiteral("Inter");
    struck.pixelSize = 64;
    struck.layers = {solidFillLayer(Qt::white)};
    const QRectF layout(0, 0, 400, 120);
    const Ink before = inkOf(skiaText(textClip(struck, QStringLiteral("nnnn")), QStringLiteral("nnnn"), layout, 1.0, -1, nullptr));
    struck.strikeEnabled = true;
    const Ink after = inkOf(skiaText(textClip(struck, QStringLiteral("nnnn")), QStringLiteral("nnnn"), layout, 1.0, -1, nullptr));
    QVERIFY2(after.count > before.count + 20, qPrintable(describe(before, after)));
}

// A repeating left→right gradient slides with its offset, and maps per word when asked.
void SkiaTest::gradientOffsetShiftsColour()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 72;
    TextShadingLayer *fill = firstTextLayerOfKind(style.layers, TextLayerKind::Fill, false);
    fill->paint.kind = TextPaintKind::Gradient;
    fill->paint.gradient.stops = {{0.0, QColor(255, 0, 0)}, {1.0, QColor(0, 0, 255)}};
    fill->paint.gradient.angle = 0.0;
    fill->paint.gradient.repeat = true;
    const QString text = QStringLiteral("WWWWWWWW");
    const QRectF layout(0, 0, 600, 140);
    const auto redX = [](const QImage &img) {
        return centroidXOf(img, [](QRgb p) { return qAlpha(p) > 200 && qRed(p) > 150 && qBlue(p) < 100; });
    };
    const QImage at0 = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    fill->paint.gradient.offset = 0.3;
    const QImage at05 = skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    QVERIFY(redX(at0) >= 0 && redX(at05) >= 0);
    QVERIFY2(qAbs(redX(at0) - redX(at05)) > 10.0, qPrintable(QStringLiteral("%1 vs %2").arg(redX(at0)).arg(redX(at05))));

    // The same gradient driven by offsetSpeed moves with time and is never cached.
    fill->paint.gradient.offset = 0.0;
    fill->paint.gradient.offsetSpeed = 0.5;
    const Clip flowing = animatedClip(style, text);
    quint64 key = 1;
    const QImage t0 = skiaTextAt(flowing, text, layout, 1.0, 0, nullptr, &key).convertToFormat(QImage::Format_RGBA8888);
    QCOMPARE(key, quint64(0));
    const QImage t1 = skiaTextAt(flowing, text, layout, 1.0, 600000).convertToFormat(QImage::Format_RGBA8888);
    QVERIFY(qAbs(redX(t0) - redX(t1)) > 10.0);

    // Mapped per word, every word starts red on its left edge.
    fill->paint.gradient.offsetSpeed = 0.0;
    fill->paint.gradient.repeat = false;
    fill->paint.gradient.space = TextGradientSpace::Word;
    const QString words = QStringLiteral("WW WW");
    const QImage perWord = skiaText(textClip(style, words), words, layout, 1.0, -1, nullptr).convertToFormat(QImage::Format_RGBA8888);
    const Ink ink = inkOf(perWord);
    // Two red runs: one at the block's left edge and one past the middle.
    int redLeft = 0, redRight = 0;
    for (int y = ink.bbox.top(); y <= ink.bbox.bottom(); ++y)
        for (int x = ink.bbox.left(); x <= ink.bbox.right(); ++x) {
            const QRgb p = perWord.pixel(x, y);
            if (qAlpha(p) > 200 && qRed(p) > 150 && qBlue(p) < 100)
                (x < ink.bbox.center().x() ? redLeft : redRight)++;
        }
    QVERIFY2(redLeft > 20 && redRight > 20, qPrintable(QStringLiteral("%1 %2").arg(redLeft).arg(redRight)));
}

// An inline wipe animator reveals the block through a soft mask travelling upward.
void SkiaTest::wipeMaskRevealsBottomUp()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 72;
    TextAnimator wipe;
    TextRangeSelector sel;
    sel.driver = TextSelectorDriver::Stagger;
    sel.domain = TextSelectorDomain::All;
    sel.staggerUs = 0;
    sel.durationUs = secondsToUs(1.0);
    sel.ease.kind = TextEaseKind::Linear;
    wipe.selectors = {sel};
    wipe.props.wipe.enabled = true;
    wipe.props.wipe.angleDeg = -90.0;
    wipe.props.wipe.softness = 0.1;
    style.animation.in.animators = {wipe};
    const QString text = QStringLiteral("WIPE");
    const QRectF layout(0, 0, 400, 140);
    const Clip clip = animatedClip(style, text, secondsToUs(3.0));
    const QImage half = skiaTextAt(clip, text, layout, 1.0, secondsToUs(0.5));
    const QImage full = skiaTextAt(clip, text, layout, 1.0, secondsToUs(2.0));
    const Ink h = inkOf(half), f = inkOf(full);
    QVERIFY2(h.count > f.count * 0.2 && h.count < f.count * 0.8, qPrintable(describe(h, f)));
    // Bottom revealed first: the half-revealed ink sits lower than the whole block's.
    QVERIFY2(centroidY(half) > centroidY(full) + 5.0, qPrintable(QStringLiteral("%1 vs %2").arg(centroidY(half)).arg(centroidY(full))));
}

// The typewriter caret appears after the last typed character and blinks.
void SkiaTest::arabicTextShapesRightToLeft()
{
    const QStringList families = QFontDatabase::families(QFontDatabase::Arabic);
    if (families.isEmpty())
        QSKIP("no Arabic font installed");
    const QString verse = QString::fromUtf8("بِسْمِ اللَّهِ الرَّحْمَنِ الرَّحِيمِ");
    const double width = 900.0;

    // Every installed Arabic face: ligatures and mark clusters differ from font to font.
    for (const QString &family : families) {
        for (const bool wrap : {false, true}) {
            TextStyle style;
            style.fontFamily = family;
            style.pixelSize = 40;
            style.wordWrap = wrap;
            const QList<text::StyledWord> words =
                text::layoutStyledText(verse, style, 1.0, width, 200.0, -1, text::WordSplit::Whole).words;
            QCOMPARE(words.size(), 4);
            for (int i = 0; i < words.size(); ++i) {
                const text::StyledWord &w = words.at(i);
                // Every word lands inside the box and paints over its own cell, not a neighbour's.
                QVERIFY2(w.inkRect.left() > -10.0 && w.inkRect.right() < width + 10.0,
                         qPrintable(QStringLiteral("word %1 ink %2..%3").arg(i).arg(w.inkRect.left()).arg(w.inkRect.right())));
                QVERIFY(w.cellRect.contains(QPointF(w.inkRect.center().x(), w.cellRect.center().y())));
                // Reading order runs right to left.
                if (i > 0)
                    QVERIFY(w.cellRect.right() <= words.at(i - 1).cellRect.left() + 0.5);
            }

            // Pieces cut per character keep the joined forms the whole line was shaped with.
            const QList<text::StyledWord> chars =
                text::layoutStyledText(verse, style, 1.0, width, 200.0, -1, text::WordSplit::Characters).words;
            QVERIFY(chars.size() > words.size());
            const auto drawnElements = [](const text::StyledWord &w) {
                int n = 0;
                for (const SkPathVerb verb : w.geometry->path.verbs())
                    n += verb != SkPathVerb::kMove;
                return n;
            };
            int wholeElements = 0;
            QRectF wholeInk;
            for (const text::StyledWord &w : words) {
                wholeElements += drawnElements(w);
                wholeInk = wholeInk.united(w.inkRect);
            }
            int charElements = 0;
            QRectF charInk;
            for (const text::StyledWord &w : chars) {
                charElements += drawnElements(w);
                charInk = charInk.united(w.inkRect);
            }
            QVERIFY2(charElements == wholeElements,
                     qPrintable(QStringLiteral("%1: %2 vs %3").arg(family).arg(charElements).arg(wholeElements)));
            QVERIFY(std::abs(charInk.left() - wholeInk.left()) < 0.5 && std::abs(charInk.right() - wholeInk.right()) < 0.5);
        }
    }
}

namespace {

const QStringList &complexScriptSamples()
{
    // Sinhala: a ZWJ conjunct (shri), yansaya, a pre-base vowel (kombuva, stored after the
    // consonant and drawn before it) and a two-part vowel; Devanagari: a conjunct plus a pre-base
    // vowel sign.
    static const QStringList samples = {
        QString::fromUtf8("ශ්‍රී"),
        QString::fromUtf8("ක්‍ය"),
        QString::fromUtf8("කෙ"),
        QString::fromUtf8("කො"),
        QString::fromUtf8("क्षि"),
    };
    return samples;
}

TextStyle layoutTestStyle()
{
    TextStyle style;
    style.pixelSize = 48;
    style.wordWrap = false;
    return style;
}

bool hasScriptFont(QFontDatabase::WritingSystem system)
{
    return !QFontDatabase::families(system).isEmpty();
}

} // namespace

// The same request lays out to the same pieces, byte for byte.
void SkiaTest::layoutIsDeterministic()
{
    const QString text = QString::fromUtf8("Hello \U0001F600 مرحبا é ශ්‍රී\nsecond line");
    TextStyle style = layoutTestStyle();
    style.wordWrap = true;
    style.accent.rule = WordAccentRule::EveryOther;
    style.accent.sizeScale = 1.4;
    for (const text::WordSplit split : {text::WordSplit::Whole, text::WordSplit::Characters}) {
        const text::TextLayoutResult a = text::layoutStyledText(text, style, 1.0, 300.0, 200.0, -1, split);
        const text::TextLayoutResult b = text::layoutStyledText(text, style, 1.0, 300.0, 200.0, -1, split);
        QVERIFY(!a.words.isEmpty());
        QCOMPARE(a.words.size(), b.words.size());
        for (int i = 0; i < a.words.size(); ++i) {
            const text::StyledWord &x = a.words.at(i);
            const text::StyledWord &y = b.words.at(i);
            QCOMPARE(x.inkRect, y.inkRect);
            QCOMPARE(x.cellRect, y.cellRect);
            QCOMPARE(x.baselineY, y.baselineY);
            QCOMPARE(x.textStart, y.textStart);
            QCOMPARE(x.textLength, y.textLength);
            QCOMPARE(x.line, y.line);
            QCOMPARE(x.index, y.index);
            QCOMPARE(x.colour, y.colour);
            QCOMPARE(x.geometry->path.countVerbs(), y.geometry->path.countVerbs());
            QCOMPARE(x.geometry->path.getBounds(), y.geometry->path.getBounds());
        }
        QCOMPARE(a.paragraph->caretStops, b.paragraph->caretStops);
        QCOMPARE(a.paragraph->lineBaseline, b.paragraph->lineBaseline);
    }
}

// textStart/textLength address the source QString in UTF-16 units, whatever Skia counts in
// internally: surrogate pairs, combining marks, ZWJ sequences and Arabic must all land on the
// characters they were cut from.
void SkiaTest::textRangesRoundTripUtf16()
{
    const QString text = QString::fromUtf8("a\U0001F600b مرحبا éx ශ්‍රී \U0001F1F1\U0001F1F0 c");
    const TextStyle style = layoutTestStyle();
    for (const text::WordSplit split : {text::WordSplit::Whole, text::WordSplit::Characters}) {
        const text::TextLayoutResult laid = text::layoutStyledText(text, style, 1.0, 2000.0, 200.0, -1, split);
        QVERIFY(!laid.words.isEmpty());
        const QList<int> &stops = laid.paragraph->caretStops;
        QVERIFY(stops.contains(0) && stops.contains(text.size()));
        QList<bool> covered(text.size(), false);
        for (const text::StyledWord &w : laid.words) {
            QVERIFY(w.textStart >= 0 && w.textLength > 0 && w.textStart + w.textLength <= text.size());
            QVERIFY2(!text.mid(w.textStart, w.textLength).trimmed().isEmpty(), "piece covers only spaces");
            // Pieces start and end at valid caret stops, so none cuts a surrogate pair, a mark or a conjunct.
            QVERIFY2(stops.contains(w.textStart), qPrintable(QString::number(w.textStart)));
            QVERIFY2(stops.contains(w.textStart + w.textLength), qPrintable(QString::number(w.textStart + w.textLength)));
            for (int p = w.textStart; p < w.textStart + w.textLength; ++p) {
                QVERIFY2(!covered.at(p), "pieces overlap");
                covered[p] = true;
            }
        }
        if (split == text::WordSplit::Whole) {
            for (int p = 0; p < text.size(); ++p)
                QVERIFY2(covered.at(p) || text.at(p).isSpace(), qPrintable(QStringLiteral("char %1 not covered").arg(p)));
        }
    }
}

// Sinhala and Devanagari go through the font collection's fallback and the shaper without a
// missing-glyph box.
void SkiaTest::complexScriptsShapeWithoutMissingGlyphs()
{
    if (!hasScriptFont(QFontDatabase::Sinhala) || !hasScriptFont(QFontDatabase::Devanagari))
        QSKIP("no Sinhala/Devanagari font installed");
    for (const QString &sample : complexScriptSamples()) {
        const text::TextLayoutResult laid =
            text::layoutStyledText(sample, layoutTestStyle(), 1.0, 600.0, 120.0, -1, text::WordSplit::Whole);
        QVERIFY2(!laid.words.isEmpty(), qPrintable(sample));
        QCOMPARE(text::unresolvedGlyphs(*laid.paragraph), 0);
        qInfo("Sinhala/Devanagari sample %s shaped with: %s", qPrintable(sample),
              qPrintable(text::firstFontFamily(*laid.paragraph)));
        QVERIFY(!laid.words.first().inkRect.isEmpty());
    }
}

// An imported font file is matched by family until it is removed again.
void SkiaTest::userFontImportResolvesAndRemoves()
{
    QStandardPaths::setTestModeEnabled(true);
    QTemporaryDir emptyRoot;
    QVERIFY(emptyRoot.isValid());
    reloadFontCatalog({emptyRoot.path()});
    reloadUserFonts();
    for (const QString &family : userFontFamilies())
        removeUserFont(family);

    const QString source = QString::fromUtf8(DRIFT_TEST_FONTS_DIR) + QStringLiteral("/anton/Anton-400.ttf");
    // Like the other font tests (SKIP_WITHOUT_FONTS): a runner without the font bundle (the macOS
    // one) has nothing to import.
    if (!QFile::exists(source))
        QSKIP("font bundle not present — see recipes/fetch-fonts.py in drift-addons");
    QTemporaryDir staging;
    QVERIFY(staging.isValid());
    const QString copy = staging.filePath(QStringLiteral("picked.ttf"));
    QVERIFY(QFile::copy(source, copy));

    TextStyle style = layoutTestStyle();
    style.fontFamily = QStringLiteral("Anton");
    auto resolved = [&] {
        const text::TextLayoutResult laid =
            text::layoutStyledText(QStringLiteral("Hello"), style, 1.0, 600.0, 120.0, -1, text::WordSplit::Whole);
        return laid.paragraph ? text::firstFontFamily(*laid.paragraph) : QString();
    };
    if (resolved() == QLatin1String("Anton"))
        QSKIP("Anton is installed system-wide");

    QString error;
    const QStringList families = importUserFontFile(copy, &error);
    QVERIFY2(!families.isEmpty(), qPrintable(error));
    QVERIFY(families.contains(QStringLiteral("Anton")));
    QVERIFY(userFontFamilies().contains(QStringLiteral("Anton")));
    QCOMPARE(resolved(), QStringLiteral("Anton"));

    QVERIFY(removeUserFont(QStringLiteral("Anton")));
    QVERIFY(!userFontFamilies().contains(QStringLiteral("Anton")));
    text::clearLayoutCache();
    QVERIFY(resolved() != QLatin1String("Anton"));

    const QString notAFont = staging.filePath(QStringLiteral("bad.ttf"));
    QFile bad(notAFont);
    QVERIFY(bad.open(QIODevice::WriteOnly));
    bad.write("not a font");
    bad.close();
    QVERIFY(importUserFontFile(notAFont, &error).isEmpty());
    QVERIFY(!error.isEmpty());
    QVERIFY(userFontFamilies().isEmpty());
    QStandardPaths::setTestModeEnabled(false);
}

void SkiaTest::systemFontFamiliesAreListed()
{
#ifdef Q_OS_LINUX
    QVERIFY(!systemFontFamilies().isEmpty());
#else
    QSKIP("system font list is only asserted on Linux");
#endif
}

// A character split may not cut a shaping cluster, even where UAX #29 has a boundary.
void SkiaTest::characterPiecesNeverSplitShapingClusters()
{
    if (!hasScriptFont(QFontDatabase::Sinhala) || !hasScriptFont(QFontDatabase::Devanagari))
        QSKIP("no Sinhala/Devanagari font installed");
    for (const QString &sample : complexScriptSamples()) {
        const text::TextLayoutResult laid =
            text::layoutStyledText(sample, layoutTestStyle(), 1.0, 600.0, 120.0, -1, text::WordSplit::Characters);
        QCOMPARE(laid.words.size(), 1);
        QCOMPARE(laid.words.first().textStart, 0);
        QCOMPARE(laid.words.first().textLength, int(sample.size()));
        QCOMPARE(laid.paragraph->caretStops, (QList<int>{0, int(sample.size())}));
    }
    // Separate words stay separate pieces.
    const QString two = complexScriptSamples().at(0) + QLatin1Char(' ') + complexScriptSamples().at(2);
    const text::TextLayoutResult laid =
        text::layoutStyledText(two, layoutTestStyle(), 1.0, 600.0, 120.0, -1, text::WordSplit::Characters);
    QCOMPARE(laid.words.size(), 2);
}

void SkiaTest::caretDrawsAfterLastVisibleFragment()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 48;
    style.animation.in = legacyTextAnimationSlot(QStringLiteral("typewriter"), 0, QStringLiteral("linear"),
                                                 QStringLiteral("character"), 100000, QStringLiteral("forward"));
    style.animation.in.params.insert(QStringLiteral("caret"), VectorSlotValue::fromScalar(1.0));
    style.animation.in.params.insert(QStringLiteral("lead"), VectorSlotValue::fromScalar(0.0));
    const QString text = QStringLiteral("type");
    const QRectF layout(0, 0, 400, 120);
    const Clip clip = animatedClip(style, text, secondsToUs(3.0));
    TextStyle bare = style;
    bare.animation.in.params.insert(QStringLiteral("caret"), VectorSlotValue::fromScalar(0.0));
    const Clip noCaret = animatedClip(bare, text, secondsToUs(3.0));
    // Blink phase 0 → on: the caret adds ink to the right of the first glyph.
    const Ink withCaret = inkOf(skiaTextAt(clip, text, layout, 1.0, 0));
    const Ink without = inkOf(skiaTextAt(noCaret, text, layout, 1.0, 0));
    QVERIFY2(withCaret.count > without.count + 20, qPrintable(describe(without, withCaret)));
    QVERIFY(withCaret.bbox.right() > without.bbox.right() + 2);
    // 250 ms in the caret is off (200 on / 300 off).
    const Ink off = inkOf(skiaTextAt(clip, text, layout, 1.0, 250000));
    const Ink offBare = inkOf(skiaTextAt(noCaret, text, layout, 1.0, 250000));
    QVERIFY2(qAbs(off.count - offBare.count) < 10, qPrintable(describe(offBare, off)));
}

namespace {

std::shared_ptr<const text::FragmentSet> editSet(const QString &string, bool wrap, double width = 600.0,
                                                 double height = 300.0, const QString &family = QString())
{
    TextStyle style = layoutTestStyle();
    style.wordWrap = wrap;
    style.align = TextAlign::Left;
    style.valign = TextVAlign::Top;
    if (!family.isEmpty())
        style.fontFamily = family;
    return text::fragmentsFor(string, style, width, height, 1.0, -1, text::WordSplit::Whole);
}

} // namespace

void SkiaTest::inlineCaretIsMonotonicOnALatinLine()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    const auto set = editSet(QStringLiteral("Hello world"), false);
    QVERIFY(set && set->paragraph);
    const QList<int> &stops = text::caretStops(*set);
    QCOMPARE(stops.size(), 12);
    double previous = -1.0;
    for (const int stop : stops) {
        const QRectF caret = text::caretRect(*set, stop);
        QVERIFY2(caret.height() > 20.0, qPrintable(QString::number(stop)));
        QVERIFY2(caret.x() > previous, qPrintable(QStringLiteral("stop %1 x %2 after %3").arg(stop).arg(caret.x()).arg(previous)));
        previous = caret.x();
    }
    QVERIFY(qAbs(text::caretRect(*set, 0).x()) < 1.0);
}

void SkiaTest::inlineCaretRunsRightToLeftInArabic()
{
    const QStringList families = QFontDatabase::families(QFontDatabase::Arabic);
    if (families.isEmpty())
        QSKIP("no Arabic font installed");
    const auto set = editSet(QString::fromUtf8("مرحبا بكم"), false, 900.0, 200.0, families.first());
    QVERIFY(set && set->paragraph);
    const QList<int> &stops = text::caretStops(*set);
    QVERIFY(stops.size() > 3);
    for (int i = 1; i < stops.size(); ++i) {
        QVERIFY2(text::caretRect(*set, stops.at(i)).x() < text::caretRect(*set, stops.at(i - 1)).x() + 0.01,
                 qPrintable(QStringLiteral("stop %1").arg(stops.at(i))));
    }
    QVERIFY(text::caretRect(*set, 0).x() > text::caretRect(*set, stops.last()).x() + 20.0);
}

void SkiaTest::inlineCaretNeverStopsInsideASinhalaConjunct()
{
    if (!hasScriptFont(QFontDatabase::Sinhala))
        QSKIP("no Sinhala font installed");
    const QString conjunct = QString::fromUtf8("ශ්‍රී");
    const auto set = editSet(conjunct, false, 600.0, 200.0, QFontDatabase::families(QFontDatabase::Sinhala).first());
    QVERIFY(set && set->paragraph);
    QCOMPARE(text::caretStops(*set), (QList<int>{0, int(conjunct.size())}));
    // Clicking anywhere across it lands on one end or the other.
    const QRectF end = text::caretRect(*set, int(conjunct.size()));
    for (double x = 0.0; x <= end.x(); x += end.x() / 8.0) {
        const int pos = text::hitTest(*set, QPointF(x, end.center().y()));
        QVERIFY2(pos == 0 || pos == conjunct.size(), qPrintable(QString::number(pos)));
    }
}

void SkiaTest::inlineHitTestInvertsCaretRect()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    const auto set = editSet(QStringLiteral("alpha beta gamma delta epsilon zeta"), true, 330.0, 300.0);
    QVERIFY(set && set->paragraph);
    QVERIFY(set->paragraph->lineStart.size() >= 2);
    for (const int stop : text::caretStops(*set)) {
        const QRectF caret = text::caretRect(*set, stop);
        const QPointF centre(caret.x(), caret.center().y());
        QCOMPARE(text::hitTest(*set, centre), stop);
    }
    // The start of a wrapped line is drawn on that line, not at the end of the one above.
    const int wrapped = set->paragraph->lineStart.at(1);
    QVERIFY(text::caretRect(*set, wrapped).y() > text::caretRect(*set, wrapped - 1).y() + 10.0);
    // The end of the text belongs to the last line.
    const int size = int(set->paragraph->text.size());
    QCOMPARE(text::caretRect(*set, size).y(), set->paragraph->lineBaseline.last() - set->paragraph->lineAscent.last());
    // Clicks above and below the block pick the first and the last line.
    QCOMPARE(text::hitTest(*set, QPointF(0, -500)), 0);
    QVERIFY(text::hitTest(*set, QPointF(5000, 5000)) >= wrapped);
}

void SkiaTest::inlineCaretOnEmptyAndBlankLines()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    const auto empty = editSet(QString(), true);
    QVERIFY(empty && empty->paragraph);
    QVERIFY(empty->frags.isEmpty());
    const QRectF emptyCaret = text::caretRect(*empty, 0);
    QVERIFY(emptyCaret.height() > 20.0);
    QVERIFY(qIsFinite(emptyCaret.x()) && qIsFinite(emptyCaret.y()));
    QCOMPARE(text::hitTest(*empty, QPointF(10, 10)), 0);

    const auto blank = editSet(QStringLiteral("  "), true);
    QVERIFY(blank && blank->paragraph);
    QVERIFY(blank->frags.isEmpty());
    QVERIFY(text::caretRect(*blank, 1).x() > text::caretRect(*blank, 0).x());

    // After a trailing newline, and between two newlines, the caret sits on a line of its own.
    const auto trailing = editSet(QStringLiteral("ab\n"), true);
    QCOMPARE(trailing->paragraph->lineStart.size(), 2);
    QVERIFY(text::caretRect(*trailing, 3).y() > text::caretRect(*trailing, 0).y() + 10.0);
    QVERIFY(qAbs(text::caretRect(*trailing, 3).x()) < 1.0);
    const auto between = editSet(QStringLiteral("a\n\nb"), true);
    QCOMPARE(between->paragraph->lineStart.size(), 3);
    const double y0 = text::caretRect(*between, 0).y();
    const double y1 = text::caretRect(*between, 2).y();
    const double y2 = text::caretRect(*between, 3).y();
    QVERIFY(y1 > y0 + 10.0 && y2 > y1 + 10.0);
}

void SkiaTest::inlineSelectionSpansWrappedLines()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    const auto set = editSet(QStringLiteral("alpha beta gamma delta epsilon zeta"), true, 330.0, 300.0);
    QVERIFY(set && set->paragraph && set->paragraph->lineStart.size() >= 2);
    const int wrapped = set->paragraph->lineStart.at(1);
    const QList<QRectF> across = text::selectionRects(*set, wrapped - 3, wrapped + 3);
    QCOMPARE(across.size(), 2);
    QVERIFY(across.at(1).y() > across.at(0).y() + 10.0);
    QVERIFY(across.at(0).width() > 1.0 && across.at(1).width() > 1.0);
    QCOMPARE(text::selectionRects(*set, 2, 5).size(), 1);
    QVERIFY(text::selectionRects(*set, 4, 4).isEmpty());
    // Reversed ends select the same span.
    QCOMPARE(text::selectionRects(*set, wrapped + 3, wrapped - 3), across);
}

void SkiaTest::inlineLineAndWordNavigation()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    const QString string = QString::fromUtf8("alpha \U0001F600 beta gamma delta epsilon zeta");
    const auto set = editSet(string, true, 330.0, 300.0);
    QVERIFY(set && set->paragraph && set->paragraph->lineStart.size() >= 2);
    const text::ParagraphLayout &layout = *set->paragraph;

    const std::pair<int, int> word = text::wordAt(*set, string.indexOf(QStringLiteral("beta")) + 1);
    QCOMPARE(string.mid(word.first, word.second - word.first), QStringLiteral("beta"));
    // Past the emoji (a surrogate pair) the offsets are still UTF-16.
    const std::pair<int, int> gamma = text::wordAt(*set, string.indexOf(QStringLiteral("gamma")));
    QCOMPARE(string.mid(gamma.first, gamma.second - gamma.first), QStringLiteral("gamma"));

    QCOMPARE(text::lineEdge(*set, 2, false), 0);
    const int lineEnd = text::lineEdge(*set, 2, true);
    QCOMPARE(lineEnd, layout.lineVisibleEnd.at(0));
    // End of a wrapped line stays on it.
    QCOMPARE(text::caretRect(*set, lineEnd).y(), text::caretRect(*set, 0).y());
    QCOMPARE(text::lineEdge(*set, int(string.size()), true), int(string.size()));
    QCOMPARE(text::lineEdge(*set, layout.lineStart.at(1) + 1, false), layout.lineStart.at(1));

    const int down = text::lineMoveCaret(*set, 3, 1);
    QVERIFY(down >= layout.lineStart.at(1));
    QVERIFY(qAbs(text::caretRect(*set, down).x() - text::caretRect(*set, 3).x()) < 40.0);
    const int back = text::lineMoveCaret(*set, down, -1, text::caretRect(*set, 3).x());
    QCOMPARE(back, 3);
    QCOMPARE(text::lineMoveCaret(*set, 3, -1), 0);
    QCOMPARE(text::lineMoveCaret(*set, 3, 99), int(string.size()));
}

// The decorations are a layer of their own over a clip that rests while it is edited; export
// builds its options from scratch and so never carries them.
void SkiaTest::inlineDecorRendersAndExportNeverCarriesIt()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    QVERIFY(!FrameCompositor::RenderOptions{}.textEdit.active());
    if (!GpuCompositor::isAvailable())
        QSKIP("GL unavailable");

    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 60;
    style.align = TextAlign::Left;
    style.animation.in = legacyTextAnimationSlot(QStringLiteral("typewriter"), 0, QStringLiteral("linear"),
                                                 QStringLiteral("character"), 1000000, QStringLiteral("forward"));
    Project project;
    project.setResolution(400, 160);
    project.tracks().clear();
    project.tracks().append(Track{.type = TrackType::Text});
    Clip clip;
    clip.id = QStringLiteral("edited");
    clip.type = ClipType::Text;
    clip.textContent = QStringLiteral("Hello");
    clip.textStyle = style;
    clip.timelineStart = 0;
    clip.timelineDuration = secondsToUs(3.0);
    clip.transformX.setKeyframe(0, 0.0);
    clip.transformY.setKeyframe(0, 0.0);
    clip.transformW.setKeyframe(0, 400.0);
    clip.transformH.setKeyframe(0, 160.0);
    project.tracks()[0].clips.append(clip);
    FrameCompositor compositor;
    compositor.setProject(&project);

    const auto bright = [](const QImage &image) {
        int count = 0;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
                count += qRed(image.pixel(x, y)) > 150 ? 1 : 0;
        return count;
    };
    // Mid-typewriter nothing has been typed yet; the edited clip rests, so the text is whole.
    const QImage plain = compositor.compositeAt(0);
    FrameCompositor::RenderOptions options;
    options.textEdit.clipId = clip.id;
    options.textEdit.cursor = 5;
    const QImage resting = compositor.compositeAt(0, options);
    QVERIFY(bright(resting) > bright(plain) + 200);

    // A selection tints behind the word; the picture changes with the selection alone.
    options.textEdit.selStart = 1;
    options.textEdit.selEnd = 4;
    options.textEdit.selectionColor = QColor(0, 0, 255, 160);
    const QImage selected = compositor.compositeAt(0, options);
    QVERIFY(selected != resting);

    // The caret on empty text still draws.
    project.tracks()[0].clips[0].textContent.clear();
    project.tracks()[0].clips[0].name.clear();
    compositor.clearNestedViewCache();
    options.textEdit.selStart = options.textEdit.selEnd = -1;
    options.textEdit.cursor = 0;
    const QImage emptyPlain = compositor.compositeAt(0);
    const QImage emptyCaret = compositor.compositeAt(0, options);
    QVERIFY(emptyCaret != emptyPlain);
    QVERIFY(bright(emptyCaret) > 10);
}

// Every SkSL effect compiles, and a shine layer renders as ink over its base.
void SkiaTest::skslEffectsCompileAndRender()
{
    for (const TextEffectSpec &spec : textShaderEffectSpecs())
        QVERIFY2(skia::textEffectCompileError(spec.id).isEmpty(),
                 qPrintable(spec.id + QLatin1String(": ") + skia::textEffectCompileError(spec.id)));
    QVERIFY(!skia::textEffectCompileError(QStringLiteral("nope")).isEmpty());

    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 72;
    const QString text = QStringLiteral("SHINE");
    const QRectF layout(0, 0, 400, 140);
    const Ink plain = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    for (const TextEffectSpec &spec : textShaderEffectSpecs()) {
        TextStyle fx = style;
        TextShadingLayer *fill = firstTextLayerOfKind(fx.layers, TextLayerKind::Fill, false);
        fill->paint.kind = TextPaintKind::Effect;
        fill->paint.effect.id = spec.id;
        const Ink ink = inkOf(skiaText(textClip(fx, text), text, layout, 1.0, -1, nullptr));
        QVERIFY2(ink.count > plain.count * 0.5, qPrintable(spec.id + QLatin1String(": ") + describe(plain, ink)));
    }
    // An animated effect is time-driven, so the painter opts out of the cache.
    TextStyle animated = style;
    TextShadingLayer *fill = firstTextLayerOfKind(animated.layers, TextLayerKind::Fill, false);
    fill->paint.kind = TextPaintKind::Effect;
    fill->paint.effect.id = QStringLiteral("shine");
    QCOMPARE(skia::makeTextPainter(textClip(animated, text), text, layout, 1.0).painter->cacheKey(), quint64(0));
}

// Every look renders something, and Neon glows outside the glyphs.
void SkiaTest::textLookRenders()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 64;
    const QString text = QStringLiteral("Look");
    const QRectF layout(0, 0, 400, 140);
    const Ink plain = inkOf(skiaText(textClip(style, text), text, layout, 1.0, -1, nullptr));
    for (const TextLook &look : textLooks()) {
        TextStyle styled = style;
        QVERIFY(applyTextLook(styled, look.id, {}));
        const Ink ink = inkOf(skiaText(textClip(styled, text), text, layout, 1.0, -1, nullptr));
        QVERIFY2(ink.count > 100, qPrintable(look.id));
        if (look.id == QLatin1String("neon"))
            QVERIFY2(ink.bbox.width() > plain.bbox.width() + 20, qPrintable(describe(plain, ink)));
    }
}

// Every built-in style pack rasterises its sample text once the In animation has settled: the
// gradient, effect, extrude and arc layers all produce ink through the shared painter.
void SkiaTest::textPacksRender()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();
    const QRectF layout(0, 0, 900, 300);
    for (const TextPreset &preset : textPresets()) {
        TextStyle style = preset.style;
        style.pixelSize = 48;
        const Clip clip = animatedClip(style, preset.sampleText, secondsToUs(4.0));
        const Ink ink = inkOf(skiaTextAt(clip, preset.sampleText, layout, 1.0, secondsToUs(2.0)));
        QVERIFY2(ink.count > 100, qPrintable(preset.id + QStringLiteral(": %1").arg(ink.count)));
    }
}

QTEST_MAIN(SkiaTest)
// 0.23: los tramos del texto se pintan con su color y su tamaño. El trozo que cae dentro del tramo
// lo lleva, y el trazado parte ahí aunque esté en medio de una palabra.
void SkiaTest::textRunsPaintWithTheirOwnColourAndSize()
{
    TextStyle style;
    style.pixelSize = 32;
    style.fontFamily = QStringLiteral("Inter");
    style.wordWrap = false;

    const QString plain = QStringLiteral("HOLA");
    const QList<text::StyledWord> one =
        text::layoutStyledText(plain, style, 1.0, 400.0, 120.0, -1, text::WordSplit::Whole).words;
    QVERIFY(!one.isEmpty());
    for (const text::StyledWord &w : one)
        QVERIFY(!w.runColorSet);

    TextStyle run = style;
    TextRun stretch;
    stretch.start = 1;
    stretch.end = 3;
    stretch.colorEnabled = true;
    stretch.color = QColor(255, 0, 0);
    run.runs = {stretch};
    const QList<text::StyledWord> pieces =
        text::layoutStyledText(plain, run, 1.0, 400.0, 120.0, -1, text::WordSplit::Whole).words;
    QVERIFY2(pieces.size() > one.size(), "el tramo tiene que partir la palabra");

    // «O» (1..2) y «L» (2..3) van en rojo; la «H» y la «A» siguen con el color del bloque.
    for (const text::StyledWord &w : pieces) {
        const bool inRun = w.textStart >= 1 && w.textStart < 3;
        QCOMPARE(w.runColorSet, inRun);
        if (inRun)
            QCOMPARE(w.runColor.name(QColor::HexArgb), QColor(255, 0, 0).name(QColor::HexArgb));
    }

    // Un tramo más grande sube el alto de su celda (el trazado se compone a ese tamaño).
    TextStyle bigger = style;
    TextRun large;
    large.start = 0;
    large.end = 4;
    large.sizeEnabled = true;
    large.sizeScale = 2.0;
    bigger.runs = {large};
    const QList<text::StyledWord> tall =
        text::layoutStyledText(plain, bigger, 1.0, 400.0, 240.0, -1, text::WordSplit::Whole).words;
    QVERIFY(!tall.isEmpty());
    // La caja de la línea la fija el bloque; lo que crece es la tinta de las letras del tramo.
    double plainH = 0, tallH = 0;
    for (const text::StyledWord &w : one)
        plainH = qMax(plainH, w.inkRect.height());
    for (const text::StyledWord &w : tall)
        tallH = qMax(tallH, w.inkRect.height());
    QVERIFY2(tallH > plainH * 1.5, qPrintable(QStringLiteral("%1 contra %2").arg(tallH).arg(plainH)));
}

// 0.24: un efecto aplicado a unas letras se queda en esas letras. Se pinta «HOLA MUNDO» con el
// tramo en «MUNDO» y se mira, píxel a píxel, que la mitad de «HOLA» sale igual que sin el efecto.
void SkiaTest::textRunEffectsStayInsideTheirLetters()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();

    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 64;
    style.wordWrap = false;
    // White letters to begin with: every case below starts from something that paints.
    style.layers = {solidFillLayer(Qt::white)};
    const QString text = QStringLiteral("HOLA MUNDO");
    const QRectF layout(0, 0, 720, 200);

    // Each painting goes onto the same canvas at the place it asks for: a stretch's effects widen
    // the block's margin (bleedFor), so the surfaces differ in size but the letters must not move.
    const QPoint origin(150, 150);
    const auto onCanvas = [&](const TextStyle &s, double scale, QRectF *letters) {
        QRectF rect;
        const QImage painted = skiaText(textClip(s, text), text, layout, scale, -1, &rect);
        QImage canvas(1200, 600, QImage::Format_RGBA8888_Premultiplied);
        canvas.fill(Qt::transparent);
        if (painted.isNull())
            return QImage();
        QPainter p(&canvas);
        p.drawImage(rect.topLeft() + origin, painted);
        p.end();
        if (letters)
            *letters = rect.translated(origin);
        return canvas;
    };
    QRectF plainRect;
    const QImage plain = onCanvas(style, 1.0, &plainRect);
    QVERIFY(!plain.isNull());

    // La mitad de «HOLA» (sin el tramo) y la de «MUNDO» (con él).
    // Keep a wide gap around the boundary at letter 5: a stretch's background bleeds a few pixels
    // past its first letter, and that must not read as a change to «HOLA».
    const QRect left(plainRect.left(), plainRect.top(), plainRect.width() * 0.30, plainRect.height());
    const QRect right(plainRect.left() + int(plainRect.width() * 0.60), plainRect.top(),
                      plainRect.width() * 0.38, plainRect.height());
    const auto pixelsIn = [](const QImage &image, const QRect &rect) {
        return image.copy(rect.intersected(image.rect())).convertToFormat(QImage::Format_RGBA8888);
    };
    const auto samePixels = [](const QImage &a, const QImage &b) {
        if (a.size() != b.size())
            return false;
        for (int y = 0; y < a.height(); ++y) {
            if (std::memcmp(a.constScanLine(y), b.constScanLine(y), size_t(a.width()) * 4) != 0)
                return false;
        }
        return true;
    };
    const auto inkIn = [](const QImage &image, const QRect &rect) {
        return inkOf(image.copy(rect.intersected(image.rect())));
    };

    // 1) Sombra roja solo en «MUNDO».
    TextStyle shadowed = style;
    TextRun shadowRun;
    shadowRun.start = 5;
    shadowRun.end = 10;
    // La pila del tramo sustituye a la del bloque, así que trae el relleno de las letras y encima su
    // sombra: es lo que manda el inspector al aplicar un estilo a unas letras.
    TextShadingLayer fill = solidFillLayer(QColor(255, 255, 255), QStringLiteral("fill"));
    TextShadingLayer shadow;
    shadow.id = QStringLiteral("shadow");
    shadow.kind = TextLayerKind::Shadow;
    shadow.enabled = true;
    shadow.paint.color = QColor(255, 0, 0);
    shadow.offsetX = 12.0;
    shadow.offsetY = 12.0;
    shadow.blur = 0.0;
    shadowRun.layersEnabled = true;
    shadowRun.layers = {shadow, fill};
    shadowed.runs = {shadowRun};
    const QImage withShadow = onCanvas(shadowed, 1.0, nullptr);
    QVERIFY(!withShadow.isNull());
    QVERIFY2(samePixels(pixelsIn(plain, left), pixelsIn(withShadow, left)),
             "la sombra del tramo cambió los píxeles de «HOLA»");
    const Ink plainRight = inkIn(plain, right);
    const Ink shadowRight = inkIn(withShadow, right);
    QVERIFY2(shadowRight.count > plainRight.count + 100,
             qPrintable(QStringLiteral("sin sombra %1, con sombra %2").arg(plainRight.count).arg(shadowRight.count)));
    // Y la sombra es roja: el canal rojo manda en lo que se añadió a la derecha.
    QVERIFY2(shadowRight.r > shadowRight.g + 20.0 && shadowRight.r > shadowRight.b + 20.0,
             qPrintable(QStringLiteral("r %1 g %2 b %3").arg(shadowRight.r).arg(shadowRight.g).arg(shadowRight.b)));

    // 2) Trazo solo en «MUNDO»: la izquierda, otra vez, intacta.
    TextStyle stroked = style;
    TextRun strokeRun;
    strokeRun.start = 5;
    strokeRun.end = 10;
    TextShadingLayer stroke;
    stroke.id = QStringLiteral("stroke");
    stroke.kind = TextLayerKind::Stroke;
    stroke.enabled = true;
    stroke.paint.color = QColor(0, 255, 0);
    stroke.width = 6.0;
    strokeRun.layersEnabled = true;
    strokeRun.layers = {fill, stroke};
    stroked.runs = {strokeRun};
    const QImage withStroke = onCanvas(stroked, 1.0, nullptr);
    QVERIFY(!withStroke.isNull());
    QVERIFY2(samePixels(pixelsIn(plain, left), pixelsIn(withStroke, left)),
             "el trazo del tramo cambió los píxeles de «HOLA»");
    QVERIFY2(inkIn(withStroke, right).count > plainRight.count + 100, "el trazo no se vio en «MUNDO»");

    // 3) Fondo solo en «MUNDO»: aparece tinta detrás de sus letras y nada a la izquierda.
    TextStyle boxed = style;
    TextRun boxRun;
    boxRun.start = 5;
    boxRun.end = 10;
    boxRun.boxEnabled = true;
    boxRun.boxColor = QColor(0, 0, 255, 255);
    boxRun.boxPadding = 10.0;
    boxed.runs = {boxRun};
    const QImage withBox = onCanvas(boxed, 1.0, nullptr);
    QVERIFY(!withBox.isNull());
    QVERIFY2(samePixels(pixelsIn(plain, left), pixelsIn(withBox, left)),
             "el fondo del tramo cambió los píxeles de «HOLA»");
    const Ink boxRight = inkIn(withBox, right);
    QVERIFY2(boxRight.count > plainRight.count + 1000, "el fondo no se vio en «MUNDO»");
    QVERIFY2(boxRight.b > 60.0, qPrintable(QStringLiteral("el fondo no es azul: b %1").arg(boxRight.b)));

    // 4) Transformación solo en «MUNDO»: sus letras se mueven, las de «HOLA» no.
    TextStyle moved = style;
    TextRun moveRun;
    moveRun.start = 5;
    moveRun.end = 10;
    moveRun.transformEnabled = true;
    moveRun.offsetY = -40.0;
    moved.runs = {moveRun};
    const QImage withMove = onCanvas(moved, 1.0, nullptr);
    QVERIFY(!withMove.isNull());
    QVERIFY2(samePixels(pixelsIn(plain, left), pixelsIn(withMove, left)),
             "la transformación del tramo cambió los píxeles de «HOLA»");
    QVERIFY2(!samePixels(pixelsIn(plain, right), pixelsIn(withMove, right)),
             "la transformación no movió «MUNDO»");
    // Moved up by 40 px: «MUNDO»'s ink rises by about that much.
    const QRect rightTall(right.left(), right.top() - 60, right.width(), right.height() + 60);
    const double risen = inkIn(plain, rightTall).bbox.center().y() - inkIn(withMove, rightTall).bbox.center().y();
    QVERIFY2(risen > 30.0 && risen < 50.0, qPrintable(QStringLiteral("subió %1 px").arg(risen)));

    // 5) The background at half scale (the preview): the box stays round «MUNDO», at half size. The
    // cells are already in output pixels; scaling them again put the box at a quarter, off the letters.
    QRectF halfRect;
    const QImage halfPlain = onCanvas(style, 0.5, &halfRect);
    const QImage halfBox = onCanvas(boxed, 0.5, nullptr);
    QVERIFY(!halfPlain.isNull() && !halfBox.isNull());
    const QRect halfRight(halfRect.left() + int(halfRect.width() * 0.60), halfRect.top(), halfRect.width() * 0.38,
                          halfRect.height());
    const QRect halfLeft(halfRect.left(), halfRect.top(), halfRect.width() * 0.30, halfRect.height());
    QVERIFY2(samePixels(pixelsIn(halfPlain, halfLeft), pixelsIn(halfBox, halfLeft)),
             "a media escala el fondo del tramo cayó sobre «HOLA»");
    const Ink halfBoxRight = inkIn(halfBox, halfRight);
    QVERIFY2(halfBoxRight.count > inkIn(halfPlain, halfRight).count + 250 && halfBoxRight.b > 60.0,
             "a media escala el fondo no quedó detrás de «MUNDO»");
}

// 0.24 (segunda tanda): la opacidad y el superíndice de unas letras, y el texto que se encoge
// para caber en su caja.
void SkiaTest::textRunOpacityScriptAndShrinkToFit()
{
    reloadFontCatalog({QString::fromUtf8(DRIFT_TEST_FONTS_DIR)});
    SKIP_WITHOUT_FONTS();

    TextStyle style;
    style.fontFamily = QStringLiteral("Inter");
    style.pixelSize = 64;
    style.wordWrap = false;
    style.layers = {solidFillLayer(Qt::white)};
    const QString text = QStringLiteral("HOLA MUNDO");
    const QRectF layout(0, 0, 720, 200);
    // Ink of an image in canvas coordinates (its painted rect placed where it goes).
    const auto inkAt = [](const QImage &image, const QRectF &rect, double fromX, double toX) {
        Ink ink = inkOf(image.copy(QRect(int(fromX - rect.left()), 0, int(toX - fromX), image.height())));
        ink.bbox.translate(int(fromX), int(rect.top()));
        return ink;
    };

    QRectF plainRect;
    const QImage plain = skiaText(textClip(style, text), text, layout, 1.0, -1, &plainRect);
    QVERIFY(!plain.isNull());
    const double split = plainRect.left() + plainRect.width() * 0.60;
    const double leftEnd = plainRect.left() + plainRect.width() * 0.30;

    // 1) «MUNDO» al 40 %: menos tinta opaca a la derecha, «HOLA» igual.
    TextStyle faded = style;
    TextRun fadeRun;
    fadeRun.start = 5;
    fadeRun.end = 10;
    fadeRun.opacityEnabled = true;
    fadeRun.opacity = 0.4;
    faded.runs = {fadeRun};
    QRectF fadedRect;
    const QImage withFade = skiaText(textClip(faded, text), text, layout, 1.0, -1, &fadedRect);
    QVERIFY(!withFade.isNull());
    const auto meanAlpha = [](const QImage &image, const QRectF &rect, double fromX, double toX) {
        const QImage img = image.convertToFormat(QImage::Format_ARGB32);
        double sum = 0;
        int n = 0;
        for (int y = 0; y < img.height(); ++y)
            for (int x = int(fromX - rect.left()); x < int(toX - rect.left()); ++x)
                if (x >= 0 && x < img.width()) {
                    sum += qAlpha(img.pixel(x, y));
                    ++n;
                }
        return n ? sum / n : 0.0;
    };
    const double plainRight = meanAlpha(plain, plainRect, split, plainRect.right());
    const double fadedRight = meanAlpha(withFade, fadedRect, split, plainRect.right());
    QVERIFY2(fadedRight < plainRight * 0.6 && fadedRight > plainRight * 0.2,
             qPrintable(QStringLiteral("sin %1, con %2").arg(plainRight).arg(fadedRight)));
    QVERIFY2(qAbs(meanAlpha(plain, plainRect, plainRect.left(), leftEnd)
                  - meanAlpha(withFade, fadedRect, plainRect.left(), leftEnd)) < 0.5,
             "la opacidad del tramo cambió «HOLA»");

    // 2) «MUNDO» en superíndice: sus letras suben y se achican, «HOLA» queda en su sitio.
    TextStyle raised = style;
    TextRun superRun;
    superRun.start = 5;
    superRun.end = 10;
    superRun.baseline = 1;
    raised.runs = {superRun};
    QRectF raisedRect;
    const QImage withSuper = skiaText(textClip(raised, text), text, layout, 1.0, -1, &raisedRect);
    QVERIFY(!withSuper.isNull());
    const Ink plainHola = inkAt(plain, plainRect, plainRect.left(), leftEnd);
    const Ink superHola = inkAt(withSuper, raisedRect, raisedRect.left(), raisedRect.left() + (leftEnd - plainRect.left()));
    QVERIFY2(qAbs(plainHola.bbox.bottom() - superHola.bbox.bottom()) <= 1,
             qPrintable(QStringLiteral("HOLA %1 contra %2").arg(plainHola.bbox.bottom()).arg(superHola.bbox.bottom())));
    const Ink superMundo = inkAt(withSuper, raisedRect, raisedRect.left() + raisedRect.width() * 0.55, raisedRect.right());
    QVERIFY2(superMundo.bbox.bottom() < plainHola.bbox.bottom() - 10,
             qPrintable(QStringLiteral("MUNDO acaba en %1, HOLA en %2").arg(superMundo.bbox.bottom()).arg(plainHola.bbox.bottom())));
    QVERIFY2(superMundo.bbox.height() < plainHola.bbox.height() * 0.8, "el superíndice no se achicó");

    // 3) Encoger para caber: un texto largo en una caja baja cabe en ella; sin la opción, no.
    TextStyle wrapped = style;
    wrapped.wordWrap = true;
    const QString longText = QStringLiteral("UN TEXTO MUY LARGO QUE NO CABE EN UNA CAJA TAN BAJA");
    const QRectF lowBox(0, 0, 400, 120);
    QRectF grownRect;
    const QImage grown = skiaText(textClip(wrapped, longText), longText, lowBox, 1.0, -1, &grownRect);
    TextStyle shrinking = wrapped;
    shrinking.shrinkToFit = true;
    QRectF shrunkRect;
    const QImage shrunk = skiaText(textClip(shrinking, longText), longText, lowBox, 1.0, -1, &shrunkRect);
    QVERIFY(!grown.isNull() && !shrunk.isNull());
    const Ink grownInk = inkOf(grown);
    const Ink shrunkInk = inkOf(shrunk);
    // The box clips what does not fit, so the overflowing text measures the box too; the letters
    // tell them apart: shrunk, they are smaller and paint much less ink.
    QVERIFY2(shrunkInk.bbox.height() <= lowBox.height() * 1.1,
             qPrintable(QStringLiteral("encogido mide %1").arg(shrunkInk.bbox.height())));
    QVERIFY2(shrunkInk.count < grownInk.count * 0.85,
             qPrintable(QStringLiteral("tinta encogida %1, sin encoger %2").arg(shrunkInk.count).arg(grownInk.count)));

    // 4) 0.30 Academia: sin ajuste de línea, el renglón encogido entra entero; antes medía justo el ancho de
    // la caja y la O y la R se salían y quedaban cortadas.
    TextStyle oneLine = style;
    oneLine.wordWrap = false;
    oneLine.shrinkToFit = true;
    const QString title = QStringLiteral("RUTA DEL LAGO");
    const QRectF narrow(0, 0, 220, 300);
    const QImage line = skiaText(textClip(oneLine, title), title, narrow, 1.0, -1, nullptr);
    QVERIFY(!line.isNull());
    const Ink lineInk = inkOf(line);
    QVERIFY(lineInk.count > 0);
    QVERIFY2(lineInk.bbox.width() <= narrow.width() - 3,
             qPrintable(QStringLiteral("la tinta mide %1 en una caja de %2").arg(lineInk.bbox.width()).arg(narrow.width())));
}

#include "tst_skia.moc"
