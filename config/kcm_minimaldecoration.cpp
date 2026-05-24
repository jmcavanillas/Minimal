#include "kcm_minimaldecoration.h"

#include "minimaldecorationsettings.h"

#include <KPluginFactory>

#include <QColorDialog>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QFormLayout>
#include <QPushButton>
#include <QSpinBox>

K_PLUGIN_CLASS_WITH_JSON(MinimalDecorationKCM, "kcm_minimaldecoration.json")

MinimalDecorationKCM::MinimalDecorationKCM(QObject *parent, const KPluginMetaData &data)
    : KCModule(parent, data)
{
    auto *layout = new QFormLayout(widget());

    m_focusedColorButton = new QPushButton(widget());
    m_focusedColorButton->setText(QStringLiteral(" "));
    layout->addRow(QStringLiteral("Focused color:"), m_focusedColorButton);

    m_baseColorButton = new QPushButton(widget());
    m_baseColorButton->setText(QStringLiteral(" "));
    layout->addRow(QStringLiteral("Base color:"), m_baseColorButton);

    m_thickness = new QSpinBox(widget());
    m_thickness->setRange(1, 48);
    m_thickness->setSuffix(QStringLiteral(" px"));
    layout->addRow(QStringLiteral("Border thickness:"), m_thickness);

    m_borderRadius = new QSpinBox(widget());
    m_borderRadius->setRange(0, 128);
    m_borderRadius->setSuffix(QStringLiteral(" px"));
    layout->addRow(QStringLiteral("Border radius:"), m_borderRadius);

    connect(m_focusedColorButton, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_focusedColorButton), widget(), QStringLiteral("Focused color"));
        if (selected.isValid()) {
            setButtonColor(m_focusedColorButton, selected);
            updateChanged();
        }
    });

    connect(m_baseColorButton, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_baseColorButton), widget(), QStringLiteral("Base color"));
        if (selected.isValid()) {
            setButtonColor(m_baseColorButton, selected);
            updateChanged();
        }
    });

    connect(m_thickness, qOverload<int>(&QSpinBox::valueChanged), this, &MinimalDecorationKCM::updateChanged);
    connect(m_borderRadius, qOverload<int>(&QSpinBox::valueChanged), this, &MinimalDecorationKCM::updateChanged);
}

void MinimalDecorationKCM::load()
{
    auto *s = MinimalDecorationSettings::self();
    s->load();

    setButtonColor(m_focusedColorButton, s->focusedColor());
    setButtonColor(m_baseColorButton, s->baseColor());
    m_thickness->setValue(s->thickness());
    m_borderRadius->setValue(s->borderRadius());

    setNeedsSave(false);
}

void MinimalDecorationKCM::save()
{
    auto *s = MinimalDecorationSettings::self();

    s->setFocusedColor(buttonColor(m_focusedColorButton));
    s->setBaseColor(buttonColor(m_baseColorButton));
    s->setThickness(m_thickness->value());
    s->setBorderRadius(m_borderRadius->value());
    s->save();

    const QDBusMessage message = QDBusMessage::createSignal(
        QStringLiteral("/KWin"),
        QStringLiteral("org.kde.KWin"),
        QStringLiteral("reloadConfig")
    );
    QDBusConnection::sessionBus().send(message);

    setNeedsSave(false);
}

void MinimalDecorationKCM::defaults()
{
    auto *s = MinimalDecorationSettings::self();
    setButtonColor(m_focusedColorButton, s->defaultFocusedColorValue());
    setButtonColor(m_baseColorButton, s->defaultBaseColorValue());
    m_thickness->setValue(s->defaultThicknessValue());
    m_borderRadius->setValue(s->defaultBorderRadiusValue());

    updateChanged();
}

void MinimalDecorationKCM::updateChanged()
{
    auto *s = MinimalDecorationSettings::self();
    const bool changed =
        buttonColor(m_focusedColorButton) != s->focusedColor()
        || buttonColor(m_baseColorButton) != s->baseColor()
        || m_thickness->value() != s->thickness()
        || m_borderRadius->value() != s->borderRadius();
    setNeedsSave(changed);
}

void MinimalDecorationKCM::setButtonColor(QPushButton *button, const QColor &color)
{
    button->setProperty("chosenColor", color);
    button->setStyleSheet(QStringLiteral("QPushButton { background-color: %1; min-height: 1.6em; }")
                              .arg(color.name(QColor::HexRgb)));
}

QColor MinimalDecorationKCM::buttonColor(const QPushButton *button) const
{
    return button->property("chosenColor").value<QColor>();
}

#include "kcm_minimaldecoration.moc"
