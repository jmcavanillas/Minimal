#include "decoration.h"
#include "minimaldecorationsettings.h"

#include <KDecoration3/DecoratedWindow>
#include <KDecoration3/DecorationSettings>

#include <KPluginFactory>

#include <QPainter>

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
        m_focusedColor = settings->focusedColor();
    }
    if (settings->baseColor().isValid()) {
        m_baseColor = settings->baseColor();
    }
    m_thickness = qBound<qreal>(1.0, qreal(settings->thickness()), 48.0);
    m_borderRadius = qBound<qreal>(0.0, qreal(settings->borderRadius()), 128.0);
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
    const QColor borderColor = window()->isActive() ? m_focusedColor : m_baseColor;
    const qreal inset = logicalThickness * 0.5;
    const QRectF strokeRect = frame.adjusted(inset, inset, -inset, -inset);

    QPen pen(borderColor);
    pen.setWidthF(logicalThickness);
    pen.setCosmetic(false);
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
