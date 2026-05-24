#pragma once

#include <KDecoration3/Decoration>
#include <QColor>
#include <QPen>

class MinimalDecoration : public KDecoration3::Decoration
{
    Q_OBJECT

public:
    explicit MinimalDecoration(QObject *parent, const QVariantList &args);
    ~MinimalDecoration() override;

    bool init() override;
    void paint(QPainter *painter, const QRectF &repaintArea) override;

private:
    struct BorderStyle {
        QColor solidColor;
        bool useGradient = false;
        QColor gradientColor1;
        QColor gradientColor2;
        int gradientAngle = 0;
    };

    void loadConfiguration();
    void recalculateBorders();
    QPen borderPenForState(bool active, qreal thickness, const QRectF &strokeRect) const;

    BorderStyle m_focusedStyle {
        .solidColor = QColor(QStringLiteral("#4f8cff")),
        .useGradient = false,
        .gradientColor1 = QColor(QStringLiteral("#4f8cff")),
        .gradientColor2 = QColor(QStringLiteral("#4f8cff")),
        .gradientAngle = 0,
    };
    BorderStyle m_baseStyle {
        .solidColor = QColor(QStringLiteral("#5a5a5a")),
        .useGradient = false,
        .gradientColor1 = QColor(QStringLiteral("#5a5a5a")),
        .gradientColor2 = QColor(QStringLiteral("#5a5a5a")),
        .gradientAngle = 0,
    };
    qreal m_thickness = 3.0;
    qreal m_borderRadius = 0.0;
};
