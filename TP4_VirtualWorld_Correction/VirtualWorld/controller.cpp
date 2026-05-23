#include "controller.h"
#include "shapefactory.h"
#include "shapemanager.h"

//#include <cstdlib>
#include <iostream>
#include <ctime>

ControllerAdd::ControllerAdd(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerAdd::control(int type, QColor col, int penw)
{
    if (shapeManager == nullptr) return;

    // Add Shape
    shapeManager->add( ShapeFactory::getShape(type,col,penw));
    // and notify
    shapeManager->notifyObserver();
}

ControllerPenColor::ControllerPenColor(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerPenColor::control(const QList<int> &ids, QColor col)
{
    if (shapeManager == nullptr) return;

    // Color Shape
    for (int id : ids)
    {
        Shape* shape = shapeManager->getShape(id);
        if (shape!=nullptr)
        {
            shape->setPenCol(col);
        }
    }
    shapeManager->notifyObserver();
}

ControllerPenWidth::ControllerPenWidth(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerPenWidth::control(const QList<int> &ids, int penw)
{
    if (shapeManager == nullptr) return;

    // PenWidth Shape
    for (int id:ids)
    {
        Shape* shape = shapeManager->getShape(id);
        if (shape!=nullptr)
        {
            shape->setPenWidth(penw);
        }
    }
    shapeManager->notifyObserver();
}

ControllerMoveShape::ControllerMoveShape(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerMoveShape::control(const QList<int>& ids, QPointF d)
{
    if (shapeManager == nullptr) return;

    // Move Shape
    for (int id:ids)
    {
        Shape* shape = shapeManager->getShape(id);
        if (shape!=nullptr)
        {
            shape->movePos(d);
        }
    }
    shapeManager->notifyObserver();
}

ControllerGroupShapes::ControllerGroupShapes(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerGroupShapes::control(const QList<int> &ids)
{
    if (shapeManager == nullptr) return;
    if (ids.isEmpty()) return;

    Group* group = new Group();
    for (int  id:ids)
    {
        Shape* shape = shapeManager->getShape(id);
        if (shape != nullptr)
        {
            group->addShape(shape->clone());
            shapeManager->remove(id);
        }

    }
    shapeManager->add(group);
    shapeManager->notifyObserver();
}

ControllerUnGroupShapes::ControllerUnGroupShapes(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerUnGroupShapes::control(const QList<int> &ids)
{
    if (shapeManager == nullptr) return;
    if (ids.isEmpty()) return;

    for (int id:ids)
    {
        Shape* shape = shapeManager->getShape(id);
        if (shape != nullptr)
        {
            for (auto child : shape->getShapeList()) {
                shapeManager->add(child->clone());
            }
        }
        shapeManager->remove(id);
    }
    shapeManager->notifyObserver();
}


ControllerRemoveShapes::ControllerRemoveShapes(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerRemoveShapes::control(const QList<int> &ids)
{
    if (shapeManager == nullptr) return;
    if (ids.isEmpty()) return;

    for (int id:ids)
    {
        Shape* shape = shapeManager->getShape(id);
        if (shape != nullptr)
        {
            shapeManager->remove(id);
        }
    }
    shapeManager->notifyObserver();
}
