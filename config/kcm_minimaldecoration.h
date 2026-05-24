#pragma once

#include <KCModule>
#include <KPluginMetaData>

class QPushButton;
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
    void updateChanged();
    void setButtonColor(QPushButton *button, const QColor &color);
    QColor buttonColor(const QPushButton *button) const;

    QPushButton *m_focusedColorButton = nullptr;
    QPushButton *m_baseColorButton = nullptr;
    QSpinBox *m_thickness = nullptr;
    QSpinBox *m_borderRadius = nullptr;
};
