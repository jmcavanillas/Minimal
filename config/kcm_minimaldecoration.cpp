#include "kcm_minimaldecoration.h"

#include "minimaldecorationsettings.h"

#include <KPluginFactory>

#include <QColorDialog>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

K_PLUGIN_CLASS_WITH_JSON(MinimalDecorationKCM, "kcm_minimaldecoration.json")

MinimalDecorationKCM::MinimalDecorationKCM(QObject *parent, const KPluginMetaData &data)
    : KCModule(parent, data)
{
    auto *rootLayout = new QVBoxLayout(widget());
    auto *statesLayout = new QHBoxLayout();
    rootLayout->addLayout(statesLayout);

    auto *focusedGroup = new QGroupBox(QStringLiteral("Focused"), widget());
    auto *focusedLayout = new QFormLayout(focusedGroup);
    statesLayout->addWidget(focusedGroup);

    auto *baseGroup = new QGroupBox(QStringLiteral("Base"), widget());
    auto *baseLayout = new QFormLayout(baseGroup);
    statesLayout->addWidget(baseGroup);

    m_focusedMode = new QComboBox(widget());
    m_focusedMode->addItem(QStringLiteral("Solid"));
    m_focusedMode->addItem(QStringLiteral("Gradient"));
    focusedLayout->addRow(QStringLiteral("Mode:"), m_focusedMode);

    m_focusedColorButton = new QPushButton(widget());
    m_focusedColorButton->setText(QStringLiteral(" "));
    focusedLayout->addRow(QStringLiteral("Color:"), m_focusedColorButton);

    m_focusedGradientColor1Button = new QPushButton(widget());
    m_focusedGradientColor1Button->setText(QStringLiteral(" "));
    focusedLayout->addRow(QStringLiteral("Gradient color 1:"), m_focusedGradientColor1Button);

    m_focusedGradientColor2Button = new QPushButton(widget());
    m_focusedGradientColor2Button->setText(QStringLiteral(" "));
    focusedLayout->addRow(QStringLiteral("Gradient color 2:"), m_focusedGradientColor2Button);

    m_focusedGradientAngle = new QSpinBox(widget());
    m_focusedGradientAngle->setRange(0, 359);
    m_focusedGradientAngle->setSuffix(QStringLiteral("°"));
    focusedLayout->addRow(QStringLiteral("Gradient angle:"), m_focusedGradientAngle);

    m_baseMode = new QComboBox(widget());
    m_baseMode->addItem(QStringLiteral("Solid"));
    m_baseMode->addItem(QStringLiteral("Gradient"));
    baseLayout->addRow(QStringLiteral("Mode:"), m_baseMode);

    m_baseColorButton = new QPushButton(widget());
    m_baseColorButton->setText(QStringLiteral(" "));
    baseLayout->addRow(QStringLiteral("Color:"), m_baseColorButton);

    m_baseGradientColor1Button = new QPushButton(widget());
    m_baseGradientColor1Button->setText(QStringLiteral(" "));
    baseLayout->addRow(QStringLiteral("Gradient color 1:"), m_baseGradientColor1Button);

    m_baseGradientColor2Button = new QPushButton(widget());
    m_baseGradientColor2Button->setText(QStringLiteral(" "));
    baseLayout->addRow(QStringLiteral("Gradient color 2:"), m_baseGradientColor2Button);

    m_baseGradientAngle = new QSpinBox(widget());
    m_baseGradientAngle->setRange(0, 359);
    m_baseGradientAngle->setSuffix(QStringLiteral("°"));
    baseLayout->addRow(QStringLiteral("Gradient angle:"), m_baseGradientAngle);

    auto *sharedGroup = new QGroupBox(QStringLiteral("Shared"), widget());
    auto *sharedLayout = new QFormLayout(sharedGroup);
    rootLayout->addWidget(sharedGroup);

    m_thickness = new QSpinBox(widget());
    m_thickness->setRange(1, 48);
    m_thickness->setSuffix(QStringLiteral(" px"));
    sharedLayout->addRow(QStringLiteral("Border thickness:"), m_thickness);

    m_borderRadius = new QSpinBox(widget());
    m_borderRadius->setRange(0, 128);
    m_borderRadius->setSuffix(QStringLiteral(" px"));
    sharedLayout->addRow(QStringLiteral("Border radius:"), m_borderRadius);

    connect(m_focusedMode, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] {
        updateModeVisibility();
        updateChanged();
    });
    connect(m_baseMode, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] {
        updateModeVisibility();
        updateChanged();
    });

    connect(m_focusedColorButton, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_focusedColorButton), widget(), QStringLiteral("Focused color"));
        if (selected.isValid()) {
            setButtonColor(m_focusedColorButton, selected);
            updateChanged();
        }
    });

    connect(m_focusedGradientColor1Button, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_focusedGradientColor1Button), widget(), QStringLiteral("Focused gradient color 1"));
        if (selected.isValid()) {
            setButtonColor(m_focusedGradientColor1Button, selected);
            updateChanged();
        }
    });
    connect(m_focusedGradientColor2Button, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_focusedGradientColor2Button), widget(), QStringLiteral("Focused gradient color 2"));
        if (selected.isValid()) {
            setButtonColor(m_focusedGradientColor2Button, selected);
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

    connect(m_baseGradientColor1Button, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_baseGradientColor1Button), widget(), QStringLiteral("Base gradient color 1"));
        if (selected.isValid()) {
            setButtonColor(m_baseGradientColor1Button, selected);
            updateChanged();
        }
    });
    connect(m_baseGradientColor2Button, &QPushButton::clicked, this, [this] {
        const QColor selected = QColorDialog::getColor(buttonColor(m_baseGradientColor2Button), widget(), QStringLiteral("Base gradient color 2"));
        if (selected.isValid()) {
            setButtonColor(m_baseGradientColor2Button, selected);
            updateChanged();
        }
    });

    connect(m_thickness, qOverload<int>(&QSpinBox::valueChanged), this, &MinimalDecorationKCM::updateChanged);
    connect(m_borderRadius, qOverload<int>(&QSpinBox::valueChanged), this, &MinimalDecorationKCM::updateChanged);
    connect(m_focusedGradientAngle, qOverload<int>(&QSpinBox::valueChanged), this, &MinimalDecorationKCM::updateChanged);
    connect(m_baseGradientAngle, qOverload<int>(&QSpinBox::valueChanged), this, &MinimalDecorationKCM::updateChanged);
}

void MinimalDecorationKCM::load()
{
    auto *s = MinimalDecorationSettings::self();
    s->load();

    setComboMode(m_focusedMode, s->focusedUseGradient() ? PaintMode::Gradient : PaintMode::Solid);
    setButtonColor(m_focusedColorButton, s->focusedColor());
    setButtonColor(m_focusedGradientColor1Button, s->focusedGradientColor1());
    setButtonColor(m_focusedGradientColor2Button, s->focusedGradientColor2());
    m_focusedGradientAngle->setValue(((s->focusedGradientAngle() % 360) + 360) % 360);

    setComboMode(m_baseMode, s->baseUseGradient() ? PaintMode::Gradient : PaintMode::Solid);
    setButtonColor(m_baseColorButton, s->baseColor());
    setButtonColor(m_baseGradientColor1Button, s->baseGradientColor1());
    setButtonColor(m_baseGradientColor2Button, s->baseGradientColor2());
    m_baseGradientAngle->setValue(((s->baseGradientAngle() % 360) + 360) % 360);

    m_thickness->setValue(s->thickness());
    m_borderRadius->setValue(s->borderRadius());
    updateModeVisibility();

    setNeedsSave(false);
}

void MinimalDecorationKCM::save()
{
    auto *s = MinimalDecorationSettings::self();

    s->setFocusedUseGradient(modeFromCombo(m_focusedMode) == PaintMode::Gradient);
    s->setFocusedColor(buttonColor(m_focusedColorButton));
    s->setFocusedGradientColor1(buttonColor(m_focusedGradientColor1Button));
    s->setFocusedGradientColor2(buttonColor(m_focusedGradientColor2Button));
    s->setFocusedGradientAngle(m_focusedGradientAngle->value());

    s->setBaseUseGradient(modeFromCombo(m_baseMode) == PaintMode::Gradient);
    s->setBaseColor(buttonColor(m_baseColorButton));
    s->setBaseGradientColor1(buttonColor(m_baseGradientColor1Button));
    s->setBaseGradientColor2(buttonColor(m_baseGradientColor2Button));
    s->setBaseGradientAngle(m_baseGradientAngle->value());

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
    setComboMode(m_focusedMode, s->defaultFocusedUseGradientValue() ? PaintMode::Gradient : PaintMode::Solid);
    setButtonColor(m_focusedColorButton, s->defaultFocusedColorValue());
    setButtonColor(m_focusedGradientColor1Button, s->defaultFocusedGradientColor1Value());
    setButtonColor(m_focusedGradientColor2Button, s->defaultFocusedGradientColor2Value());
    m_focusedGradientAngle->setValue(((s->defaultFocusedGradientAngleValue() % 360) + 360) % 360);

    setComboMode(m_baseMode, s->defaultBaseUseGradientValue() ? PaintMode::Gradient : PaintMode::Solid);
    setButtonColor(m_baseColorButton, s->defaultBaseColorValue());
    setButtonColor(m_baseGradientColor1Button, s->defaultBaseGradientColor1Value());
    setButtonColor(m_baseGradientColor2Button, s->defaultBaseGradientColor2Value());
    m_baseGradientAngle->setValue(((s->defaultBaseGradientAngleValue() % 360) + 360) % 360);

    m_thickness->setValue(s->defaultThicknessValue());
    m_borderRadius->setValue(s->defaultBorderRadiusValue());

    updateModeVisibility();
    updateChanged();
}

void MinimalDecorationKCM::updateChanged()
{
    auto *s = MinimalDecorationSettings::self();
    const bool changed =
        (modeFromCombo(m_focusedMode) == PaintMode::Gradient) != s->focusedUseGradient()
        ||
        buttonColor(m_focusedColorButton) != s->focusedColor()
        || buttonColor(m_focusedGradientColor1Button) != s->focusedGradientColor1()
        || buttonColor(m_focusedGradientColor2Button) != s->focusedGradientColor2()
        || m_focusedGradientAngle->value() != (((s->focusedGradientAngle() % 360) + 360) % 360)
        || (modeFromCombo(m_baseMode) == PaintMode::Gradient) != s->baseUseGradient()
        || buttonColor(m_baseColorButton) != s->baseColor()
        || buttonColor(m_baseGradientColor1Button) != s->baseGradientColor1()
        || buttonColor(m_baseGradientColor2Button) != s->baseGradientColor2()
        || m_baseGradientAngle->value() != (((s->baseGradientAngle() % 360) + 360) % 360)
        || m_thickness->value() != s->thickness()
        || m_borderRadius->value() != s->borderRadius();
    setNeedsSave(changed);
}

void MinimalDecorationKCM::updateModeVisibility()
{
    const bool focusedGradient = modeFromCombo(m_focusedMode) == PaintMode::Gradient;
    m_focusedColorButton->setEnabled(!focusedGradient);
    m_focusedGradientColor1Button->setEnabled(focusedGradient);
    m_focusedGradientColor2Button->setEnabled(focusedGradient);
    m_focusedGradientAngle->setEnabled(focusedGradient);

    const bool baseGradient = modeFromCombo(m_baseMode) == PaintMode::Gradient;
    m_baseColorButton->setEnabled(!baseGradient);
    m_baseGradientColor1Button->setEnabled(baseGradient);
    m_baseGradientColor2Button->setEnabled(baseGradient);
    m_baseGradientAngle->setEnabled(baseGradient);
}

MinimalDecorationKCM::PaintMode MinimalDecorationKCM::modeFromCombo(const QComboBox *combo) const
{
    return combo->currentIndex() == int(PaintMode::Gradient) ? PaintMode::Gradient : PaintMode::Solid;
}

void MinimalDecorationKCM::setComboMode(QComboBox *combo, PaintMode mode)
{
    combo->setCurrentIndex(int(mode));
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
