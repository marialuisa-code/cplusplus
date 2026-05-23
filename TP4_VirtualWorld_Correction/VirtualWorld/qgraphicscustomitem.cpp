#include "qgraphicscustomitem.h"

QGraphicsCustomEllipseItem::QGraphicsCustomEllipseItem(qreal x, qreal y, qreal w, qreal h, QColor c, int pw,
                                                       QGraphicsItem *parent)
    : QGraphicsEllipseItem(x,y,w,h,parent), color(c), penwidth(pw)
{
}

void QGraphicsCustomEllipseItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QRectF rect = boundingRect();
    Q_UNUSED(option)
    Q_UNUSED(widget)

    QPen pen(color, penwidth);
    painter->setPen(pen);
    painter->drawEllipse(rect);
}

QGraphicsCustomRectItem::QGraphicsCustomRectItem(qreal x, qreal y, qreal w, qreal h, QColor c, int pw,
                                                 QGraphicsItem *parent)
    : QGraphicsRectItem(x,y,w,h,parent), color(c), penwidth(pw)
{
}

void QGraphicsCustomRectItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    QRectF rect = boundingRect();
    Q_UNUSED(option)
    Q_UNUSED(widget)

    QPen pen(color, penwidth);
    painter->setPen(pen);
    painter->drawRect(rect);
}
