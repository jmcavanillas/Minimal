#include "decoration.h"
#include "minimaldecorationsettings.h"

#include <KDecoration3/DecoratedWindow>
#include <KDecoration3/DecorationSettings>

#include <KPluginFactory>

#include <QLinearGradient>
#include <QPainter>
#include <QtMath>

K_PLUGIN_FACTORY_WITH_JSON(
    MyDecorationFactory,
    "metadata.json",
    registerPlugin<MinimalDecoration>();
)

MinimalDecoration::MinimalDecoration(QObject *parent, const QVariantList &args)
    : KDecoration3::Decoration(parent, args)
{
}

MinimalDecoration::~MinimalDecoration() = default;

bool MinimalDecoration::init()
{
    loadConfiguration();

    connect(window(), &KDecoration3::DecoratedWindow::activeChanged, this, [this] {
        update();
    });
    connect(window(), &KDecoration3::DecoratedWindow::maximizedChanged, this, [this] {
        recalculateBorders();
        update();
    });
    connect(window(), &KDecoration3::DecoratedWindow::scaleChanged, this, [this] {
        recalculateBorders();
        update();
    });
    connect(settings().get(), &KDecoration3::DecorationSettings::reconfigured, this, [this] {
        loadConfiguration();
        recalculateBorders();
        update();
    });

    recalculateBorders();

    return true;
}

void MinimalDecoration::loadConfiguration()
{
    auto *settings = MinimalDecorationSettings::self();
    settings->load();

    if (settings->focusedColor().isValid()) {
        m_focusedStyle.solidColor = settings->focusedColor();
    }
    m_focusedStyle.useGradient = settings->focusedUseGradient();
    if (settings->focusedGradientColor1().isValid()) {
        m_focusedStyle.gradientColor1 = settings->focusedGradientColor1();
    }
    if (settings->focusedGradientColor2().isValid()) {
        m_focusedStyle.gradientColor2 = settings->focusedGradientColor2();
    }
    m_focusedStyle.gradientAngle = ((settings->focusedGradientAngle() % 360) + 360) % 360;

    if (settings->baseColor().isValid()) {
        m_baseStyle.solidColor = settings->baseColor();
    }
    m_baseStyle.useGradient = settings->baseUseGradient();
    if (settings->baseGradientColor1().isValid()) {
        m_baseStyle.gradientColor1 = settings->baseGradientColor1();
    }
    if (settings->baseGradientColor2().isValid()) {
        m_baseStyle.gradientColor2 = settings->baseGradientColor2();
    }
    m_baseStyle.gradientAngle = ((settings->baseGradientAngle() % 360) + 360) % 360;

    m_thickness = qBound<qreal>(1.0, qreal(settings->thickness()), 48.0);
    m_borderRadius = qBound<qreal>(0.0, qreal(settings->borderRadius()), 128.0);
}

QPen MinimalDecoration::borderPenForState(bool active, qreal thickness, const QRectF &strokeRect) const
{
    const BorderStyle &style = active ? m_focusedStyle : m_baseStyle;
    if (!style.useGradient) {
        QPen solidPen(style.solidColor);
        solidPen.setWidthF(thickness);
        solidPen.setCosmetic(false);
        return solidPen;
    }

    const qreal radians = qDegreesToRadians(qreal(style.gradientAngle));
    const QPointF center = strokeRect.center();
    const qreal halfDiagonal = std::hypot(strokeRect.width(), strokeRect.height()) * 0.5;
    const QPointF direction(std::cos(radians), std::sin(radians));
    QLinearGradient gradient(center - direction * halfDiagonal, center + direction * halfDiagonal);
    gradient.setColorAt(0.0, style.gradientColor1);
    gradient.setColorAt(1.0, style.gradientColor2);

    QPen gradientPen(QBrush(gradient), thickness);
    gradientPen.setCosmetic(false);
    return gradientPen;
}

void MinimalDecoration::recalculateBorders()
{
    const bool maximized = window()->isMaximized();
    const qreal scale = window()->scale();
    const qreal logicalThickness = maximized ? 0.0 : m_thickness / qMax<qreal>(scale, 1.0);
    const qreal logicalRadius = maximized ? 0.0 : m_borderRadius / qMax<qreal>(scale, 1.0);

    setBorders(QMarginsF(logicalThickness, logicalThickness, logicalThickness, logicalThickness));
    setResizeOnlyBorders(QMarginsF(logicalThickness, logicalThickness, logicalThickness, logicalThickness));
    setBorderRadius(KDecoration3::BorderRadius(logicalRadius));
}

void MinimalDecoration::paint(QPainter *painter, const QRectF &repaintArea)
{
    Q_UNUSED(repaintArea)

    if (window()->isMaximized()) {
        return;
    }

    painter->save();
    const QRectF frame = rect();
    const qreal scale = window()->scale();
    const qreal logicalThickness = m_thickness / qMax<qreal>(scale, 1.0);
    const qreal logicalRadius = m_borderRadius / qMax<qreal>(scale, 1.0);
    painter->setRenderHint(QPainter::Antialiasing, logicalRadius > 0.0);
    const qreal inset = logicalThickness * 0.5;
    const QRectF strokeRect = frame.adjusted(inset, inset, -inset, -inset);

    QPen pen = borderPenForState(window()->isActive(), logicalThickness, strokeRect);
    pen.setJoinStyle(logicalRadius > 0.0 ? Qt::RoundJoin : Qt::MiterJoin);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);

    if (logicalRadius <= 0.0) {
        painter->drawRect(strokeRect);
    } else {
        painter->drawRoundedRect(strokeRect, logicalRadius, logicalRadius);
    }

    painter->restore();
}

#include "decoration.moc"
