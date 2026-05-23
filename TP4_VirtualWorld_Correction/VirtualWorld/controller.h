#pragma once
#include "shapemanager.h"
#include <QPointF>

class ControllerAdd
{
    ShapeManager* shapeManager;
public:
    ControllerAdd(ShapeManager* = nullptr);
    void control(int type, QColor col, int penw);
};

class ControllerPenColor
{
    ShapeManager* shapeManager;
public:
    ControllerPenColor(ShapeManager* = nullptr);
    void control(const QList<int> &ids, QColor col);
};

class ControllerPenWidth
{
    ShapeManager* shapeManager;
public:
    ControllerPenWidth(ShapeManager* = nullptr);
    void control(const QList<int> &ids, int penw);
};

class ControllerMoveShape
{
    ShapeManager* shapeManager;
public:
    ControllerMoveShape(ShapeManager* = nullptr);
    void control(const QList<int> &items, QPointF d);
};

class ControllerGroupShapes
{
    ShapeManager* shapeManager;
public:
    ControllerGroupShapes(ShapeManager* = nullptr);
    void control(const QList<int> &ids);
};

class ControllerUnGroupShapes
{
    ShapeManager* shapeManager;
public:
    ControllerUnGroupShapes(ShapeManager* = nullptr);
    void control(const QList<int> &ids);
};

class ControllerRemoveShapes
{
    ShapeManager* shapeManager;
public:
    ControllerRemoveShapes(ShapeManager* = nullptr);
    void control(const QList<int> &ids);
};
