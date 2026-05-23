#pragma once
#include <QPointF>
#include <QGraphicsItem>
#include <QRandomGenerator>
#include <QColor>
#include <QPen>

class Circle
{
private:
    double radius;
    QPointF pos; // center of the shape
    QColor pencolor; // color of the shape
    int id; // its id
    static int current_id; // number of shapes already created => next id

public:
    Circle();
    Circle(QPointF, double, QColor c = QColor::fromRgb(QRandomGenerator::global()->generate()));

    QGraphicsItem* getGraphicsItem() const;
    QString type() const;
    void setPos(QPointF newPos);
    void movePos(QPointF disp);
    void setPenCol(const QColor &newPenCol);
    int getId() const;
};
