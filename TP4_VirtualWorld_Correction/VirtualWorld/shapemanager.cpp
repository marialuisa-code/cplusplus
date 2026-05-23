#include "shapemanager.h"


ShapeManager::ShapeManager() : Observable(), selected(nullptr)
{}

ShapeManager::~ShapeManager() {
    for (auto s:shapes)
        delete s;
}

void ShapeManager::add(Shape* shape)
{
    if (shape == nullptr) return;

    shapes.append(shape);
    //    notifyObserver(); // notify in Controller
}

void ShapeManager::remove(int id)
{
    // circulating with iterator to use erase!
    // other option with index and shapes.remove(index)
    for (auto it=shapes.begin(); it!=shapes.end(); ++it)
    {
        if ( (*it)->id == id) {
            delete *it;
            shapes.erase(it);
            break;
        }
    }
//    notifyObserver(); // notify in Controller
}


void ShapeManager::moveShape(QPointF pos)
{
	if (selected == nullptr) return;

    selected->pos = pos;
}

/**
 * @brief ShapeManager::selectShape select a shape by id,
 *  and set selected attribute
 * @param id
 * @return true if shape exists
 * @note this is very bad implementation...
 * @todo to be replaced by @getShape method, handling multiple selections
 */
[[deprecated("Use getShape(int id) instead.")]]
bool ShapeManager::selectShape(int id)
{
	selected = nullptr;
    for (Shape* shape : shapes)
	{
		if (shape->id == id)
		{
			selected = shape;
			return true;
		}
        //shapes in a group, if any
        for (auto child : shape->getShapeList()) {
            if (child->id == id)
            {
                selected = child;
                return child;
            }
        }
    }

	return false;
}

/**
 * @brief ShapeManager::getShape return shape with id
 * @param id
 * @return pointer on shape or nullptr
 * @note only circulate 1 children level
 * @todo circulate all children levels => update getId to return a list of ids...
 */
Shape* ShapeManager::getShape(int id)
{
    for (Shape* shape : shapes)
    {
        auto found = shape->getShape(id);
        if (found != nullptr)
            return found;
        /*        if (shape->id == id)
        {
            return shape;
        }
        //shapes in a group, if any
        for (auto child : shape->getShapeList()) {
            if (child->id == id)
            {
                selected = child;
                return child;
            }
        }
        */
    }
    return nullptr;
}
