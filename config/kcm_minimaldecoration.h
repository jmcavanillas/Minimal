#pragma once

#include <KCModule>
#include <KPluginMetaData>

class QPushButton;
class QComboBox;
class QSpinBox;

class MinimalDecorationKCM : public KCModule
{
    Q_OBJECT

public:
    explicit MinimalDecorationKCM(QObject *parent, const KPluginMetaData &data);
    ~MinimalDecorationKCM() override = default;

    void load() override;
    void save() override;
    void defaults() override;

private:
    enum class PaintMode {
        Solid = 0,
        Gradient = 1
    };

    void updateChanged();
    void updateModeVisibility();
    PaintMode modeFromCombo(const QComboBox *combo) const;
    void setComboMode(QComboBox *combo, PaintMode mode);
    void setButtonColor(QPushButton *button, const QColor &color);
    QColor buttonColor(const QPushButton *button) const;

    QComboBox *m_focusedMode = nullptr;
    QPushButton *m_focusedColorButton = nullptr;
    QPushButton *m_focusedGradientColor1Button = nullptr;
    QPushButton *m_focusedGradientColor2Button = nullptr;
    QSpinBox *m_focusedGradientAngle = nullptr;
    QComboBox *m_baseMode = nullptr;
    QPushButton *m_baseColorButton = nullptr;
    QPushButton *m_baseGradientColor1Button = nullptr;
    QPushButton *m_baseGradientColor2Button = nullptr;
    QSpinBox *m_baseGradientAngle = nullptr;
    QSpinBox *m_thickness = nullptr;
    QSpinBox *m_borderRadius = nullptr;
};
