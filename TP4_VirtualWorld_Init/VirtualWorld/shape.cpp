#include "shape.h"

int Circle::current_id=1; // added

Circle::Circle() : id(current_id++)
{
    pos = QPointF(-1, -1);
    pencolor = QColor::fromRgb(QRandomGenerator::global()->generate());
    radius = 0.;
}

Circle::Circle(QPointF p, double r, QColor c) : radius(r), id(current_id++)
{
    pos = p;
    pencolor = c;
}


QGraphicsItem* Circle::getGraphicsItem() const
{
    // construct Ellipse Item from the default surrounding QRectF
    QGraphicsItem* item = new QGraphicsEllipseItem(pos.x()-radius, pos.y()-radius, radius*2., radius*2.);

    item->setData(0,id);
    // QGraphicsEllipseItem inherits both from QGraphicsItem & QAbstractGraphicsShapeItem
    // this latter holds the setPen() method
    dynamic_cast<QAbstractGraphicsShapeItem*>(item)->setPen(QPen(pencolor,2));
    return item;
}

void Circle::setPos(QPointF newPos)
{
    pos = newPos;
}

void Circle::movePos(QPointF disp)
{
    pos += disp;
}

void Circle::setPenCol(const QColor &newPenCol)
{
    pencolor = newPenCol;
}

int Circle::getId() const
{
    return id;
}

QString Circle::type() const
{
    return "Circle";
}
