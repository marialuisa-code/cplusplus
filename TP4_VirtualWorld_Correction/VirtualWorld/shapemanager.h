#pragma once

#include "shape.h"
#include "observer.h"
#include <QVector>
#include <QPointF>

class ShapeManager : public Observable
{
private:
	QVector<Shape*> shapes;
	Shape* selected;

public:
    ShapeManager();
    ~ShapeManager();
    void add(Shape*);
    void remove(int);
    void moveShape(QPointF);

	bool selectShape(int);
    Shape* getShape(int id);

	const QVector<Shape*>& getShapes() const {return shapes;}
};

