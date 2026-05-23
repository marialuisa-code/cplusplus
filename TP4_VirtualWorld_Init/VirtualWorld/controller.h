#pragma once
#include "shapemanager.h"
#include <QPointF>

class ControllerAdd
{
    ShapeManager* shapeManager;
public:
    ControllerAdd(ShapeManager* = nullptr);
    void control(int type, QColor col);
};

class ControllerMoveShape
{
    ShapeManager* shapeManager;
public:
    ControllerMoveShape(ShapeManager* = nullptr);
    void control(const QList<int> &items, QPointF d);
};
