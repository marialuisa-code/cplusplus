#include "controller.h"
#include "shapemanager.h"

#include <cstdlib>
#include <iostream>
#include <ctime>

ControllerAdd::ControllerAdd(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerAdd::control(int type, QColor col)
{
    if (shapeManager == nullptr) return;

    // Add Shape
    // TODO : call Factory here!
    shapeManager->add(new Circle(QPointF(std::rand() % 400 - 200, std::rand() % 400 - 200), std::rand() % 100));
    //shapeManager->add(new Circle(QPointF(0., 0.), 100.));
}

ControllerMoveShape::ControllerMoveShape(ShapeManager* sm) : shapeManager(sm)
{}

void ControllerMoveShape::control(const QList<int>& ids, QPointF d)
{
    if (shapeManager == nullptr) return;

    // Move Shape
    for (int id:ids)
    {
        Circle* shape = shapeManager->getShape(id);
        if (shape!=nullptr)
        {
            shape->movePos(d);
        }
    }
    shapeManager->notifyObserver();
}

