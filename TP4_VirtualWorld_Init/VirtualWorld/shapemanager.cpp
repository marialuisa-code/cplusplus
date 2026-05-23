#include "shapemanager.h"


ShapeManager::ShapeManager() : Observable()
{}

ShapeManager::~ShapeManager() {
    // delete shapes here!!
}

void ShapeManager::add(Circle* shape)
{
    if (shape == nullptr) return;

    shapes.append(shape);
    notifyObserver();
}


void ShapeManager::moveShape(int id, QPointF pos)
{
    Circle* shape= getShape(id);
    if (shape == nullptr) return;

    shape->setPos(pos);
}

Circle* ShapeManager::getShape(int id)
{
    for (Circle* shape : shapes)
    {
        if (shape->getId() == id)
        {
            return shape;
        }
    }
    return nullptr;
}
