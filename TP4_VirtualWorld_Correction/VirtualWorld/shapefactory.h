#pragma once
#include "shape.h"

class ShapeFactory {
public:
    static Shape* getShape(int type, QColor pencolor, int penwidth) {
        // Add Shape
        switch (type) {
        case -2: // Circle
            // pos and radius
            return new Circle(QPointF(QRandomGenerator::global()->bounded(-200,200), QRandomGenerator::global()->bounded(-200,200)),
                              QRandomGenerator::global()->bounded(0,100)
                              /*random color and width=0 by default*/);
            break;
        case -3: // Square
            // pos and side
            return new Square(QPointF(QRandomGenerator::global()->bounded(-200,200), QRandomGenerator::global()->bounded(-200,200)),
                              QRandomGenerator::global()->bounded(0,100),
                              pencolor, penwidth);
            break;
        case -4: // Rectangle
            // pos and width/height
            return new Rectangle(QPointF(QRandomGenerator::global()->bounded(-200,200), QRandomGenerator::global()->bounded(-200,200)),
                                 QRandomGenerator::global()->bounded(0,100), QRandomGenerator::global()->bounded(0,100),
                                 pencolor, penwidth);
            break;
        case -5: // Car
        {
            // Group
            Group *car=new Group();
            QPointF c= QPointF(QRandomGenerator::global()->bounded(-200,200), QRandomGenerator::global()->bounded(-200,200));
            double h=QRandomGenerator::global()->bounded(0,100);
            car->addShape(new Rectangle(c, h, 3.*h,
                                      pencolor, penwidth));
            car->addShape(new Rectangle(c+QPointF(h/4.,-h/2.-h/4.), h/2., h,
                                      pencolor, penwidth));
            car->addShape(new Circle(c+QPointF(h,h/2.), h/3.,
                                   pencolor, penwidth));
            car->addShape(new Circle(c+QPointF(-h,h/2.), h/3.,
                                   pencolor, penwidth));
            return car;
            break;
        }
        case -6: // Mickey
        {
            // Group
            Group *mickey= new Group();
            QPointF c= QPointF(QRandomGenerator::global()->bounded(-200,200), QRandomGenerator::global()->bounded(-200,200));
            double r=QRandomGenerator::global()->bounded(0,100);
            mickey->Group::addShape(new Circle(c, r,
                                          pencolor, penwidth));
            mickey->addShape(new Circle(c+QPointF(-r/1.1,-r*1.2), r/2.,
                                   pencolor, penwidth));
            mickey->addShape(new Circle(c+QPointF(+r/1.1,-r*1.2), r/2.,
                                   pencolor, penwidth));
            return mickey;
            break;
        }
        case -7: // Etc...
            qDebug() << "to be continued...";
            break;
        }
        return nullptr;
    }
};
