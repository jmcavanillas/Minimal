#pragma once

#include <KDecoration3/Decoration>
#include <QColor>

class MinimalDecoration : public KDecoration3::Decoration
{
    Q_OBJECT

public:
    explicit MinimalDecoration(QObject *parent, const QVariantList &args);
    ~MinimalDecoration() override;

    bool init() override;
    void paint(QPainter *painter, const QRectF &repaintArea) override;

private:
    void loadConfiguration();
    void recalculateBorders();

    QColor m_focusedColor = QColor(QStringLiteral("#4f8cff"));
    QColor m_baseColor = QColor(QStringLiteral("#5a5a5a"));
    qreal m_thickness = 3.0;
    qreal m_borderRadius = 0.0;
};
