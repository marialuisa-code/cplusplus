#pragma once
#include <QPointF>
#include <QGraphicsItem>
#include <QRandomGenerator>
#include <QColor>
#include <QPen>

class Shape
{
public: // to be accessible by ShapeManager
    QPointF pos; // pos of the shape
    QColor pencolor; // color of the shape
    int penwidth; // width of the shape
    int id; // its id

    static int current_id; // number of shapes already created => next id

public:
    Shape(QPointF pos=QPointF(-1, -1),
          QColor col= QColor::fromRgb(QRandomGenerator::global()->generate()),
          int penw=1)
        :pos(pos), pencolor(col), penwidth(penw), id(current_id++) {
    }
    virtual ~Shape() = default;
    virtual Shape* clone() const =0;

    virtual QGraphicsItem* getGraphicsItem() const = 0;
    virtual QString type() const = 0;
    virtual QList<Shape *> getShapeList() const;
    virtual Shape *getShape(int id);
    QPointF getPos() const;
    virtual void setPos(QPointF newPos);
    virtual void movePos(QPointF disp);
    virtual void setPenCol(const QColor &newPenCol);
    virtual void setPenWidth(int newPenWidth);
};

class Group : public Shape
{
    QList<Shape*> shapeList;
public:
    Group();
    Group(const Group& other);
    ~Group();
    Shape* clone() const override;

    QGraphicsItem* getGraphicsItem() const override;
    QString type() const override;

    void movePos(QPointF disp) override;
    void addShape(Shape *shape);
    void removeShape();
    QList<Shape *> getShapeList() const override;
    virtual Shape* getShape(int id) override;
    void setPenCol(const QColor &newPenCol) override;
    void setPenWidth(int newPenWidth) override;
};


class Circle : public Shape
{
private:
	double radius;
public: 
    Circle(QPointF =QPointF(-1, -1), double =10.,
           QColor col = QColor::fromRgb(QRandomGenerator::global()->generate()),
           int penw=0);
    Circle(const Circle& other);
    ~Circle() { qDebug() << "[-] Circle"; }
    Shape* clone() const override;

    QGraphicsItem* getGraphicsItem() const override;
    QString type() const override;
};

class Rectangle : public Shape
{
private:
    double width,height;
public:
    Rectangle(QPointF =QPointF(-1, -1), double =10., double =10.,
              QColor col = QColor::fromRgb(QRandomGenerator::global()->generate()),
              int width=0);
    Rectangle(const Rectangle& other);
    ~Rectangle() { qDebug() << "[-] Rectangle"; }
    Shape* clone() const override;

    QGraphicsItem *getGraphicsItem() const override;
    QString type() const override;
};

class Square : public Shape
{
private:
    double side;
public:
    Square(QPointF =QPointF(-1, -1), double =10.,
           QColor col = QColor::fromRgb(QRandomGenerator::global()->generate()),
           int width=0);
    Square(const Square& other);
    ~Square() { qDebug() << "[-] Square"; }
    Shape* clone() const override;

    QGraphicsItem* getGraphicsItem() const override;
    QString type() const override;
};
