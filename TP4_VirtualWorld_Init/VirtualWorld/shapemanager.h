#pragma once

#include "shape.h"
#include "observer.h"
#include <QVector>
#include <QPointF>

class ShapeManager : public Observable
{
private:
    QVector<Circle*> shapes;

public:
    ShapeManager();
    ~ShapeManager();
    void add(Circle*);
    void moveShape(int,QPointF);

    Circle* getShape(int);

    const QVector<Circle*>& getShapes() const {return shapes;}
};

