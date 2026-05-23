#pragma once
#include <QGraphicsItem>
#include <QPainter>

class QGraphicsCustomEllipseItem : public QGraphicsEllipseItem
{
    QColor color;
    int penwidth;
public:
    QGraphicsCustomEllipseItem(qreal x, qreal y, qreal w, qreal h, QColor c, int pw, QGraphicsItem *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

class QGraphicsCustomRectItem : public QGraphicsRectItem
{
    QColor color;
    int penwidth;
public:
    QGraphicsCustomRectItem(qreal x, qreal y, qreal w, qreal h, QColor c, int pw, QGraphicsItem *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};
