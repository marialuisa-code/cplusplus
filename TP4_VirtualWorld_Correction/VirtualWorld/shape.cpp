#include "shape.h"
#include "qgraphicscustomitem.h"

int Shape::current_id=1; // added


QPointF Shape::getPos() const
{
    return pos;
}

void Shape::setPos(QPointF newPos)
{
    pos = newPos;
}

void Shape::movePos(QPointF disp)
{
    pos += disp;
}

void Shape::setPenCol(const QColor &newPenCol)
{
    pencolor = newPenCol;
}

void Group::setPenCol(const QColor &newPenCol)
{
    for (auto shape : shapeList) {
        shape->setPenCol(newPenCol);
    }
}

void Shape::setPenWidth(int newPenWidth)
{
    penwidth = newPenWidth;
}

void Group::setPenWidth(int newPenWidth)
{
    for (auto shape : shapeList) {
        shape->setPenWidth(newPenWidth);
    }
}

QList<Shape *> Shape::getShapeList() const
{
    return QList<Shape *>(); // empty list
}

Shape* Shape::getShape(int id) {
    if (this->id == id)
    {
        return this;
    }
    return nullptr;
}

QGraphicsItem* Group::getGraphicsItem() const
{
    QGraphicsItemGroup* group= new QGraphicsItemGroup();
    for (auto shape : shapeList) {
        group->addToGroup(shape->getGraphicsItem());
    }
    // qDebug() << group->sceneBoundingRect().center();
    group->setData(0,id);
    return group;
}


QString Group::type() const
{
    return "Group";
}

void Group::movePos(QPointF disp)
{
    pos += disp;
    for (auto child : getShapeList()) {
           child->movePos(disp);
    }
}

QList<Shape *> Group::getShapeList() const
{
    return shapeList;
}

Shape* Group::getShape(int id) {
    if (this->id == id)
    {
        return this;
    }
    for (auto child : getShapeList()) {
        if (child->getShape(id) != nullptr)
            return child;
    }
    return nullptr;
}

void Group::addShape(Shape *shape) {
    shapeList.append(shape);
}

/**
 * @brief Group::removeShape remove a shape from the group
 */
void Group::removeShape() {
    // todo
}

Group::Group() :Shape() {
}

Group::Group(const Group& other) :Shape(other.pos, other.pencolor,other.penwidth) {
    for (auto shape : other.shapeList) {
        shapeList.append(shape->clone());
    }
}

Group::~Group() {
    qDebug() << "[-] Group";
    for (auto s:shapeList)
        delete s;
}

Shape* Group::clone() const {
    return new Group(*this);
}

Circle::Circle(QPointF p, double r, QColor col, int penw) : Shape(p,col,penw), radius(r)
{}

Circle::Circle(const Circle& other) :Shape(other.pos, other.pencolor, other.penwidth),radius(other.radius) {
}

Shape* Circle::clone() const {
    return new Circle(*this);
}

QGraphicsItem *Circle::getGraphicsItem() const
{
    // construct Ellipse Item from the default surrounding QRectF
    QGraphicsItem* item = new QGraphicsEllipseItem(pos.x()-radius, pos.y()-radius, radius*2., radius*2.);
    // alternative: customize our own EllipseItem, and override paint()
    // QGraphicsItem* item = new QGraphicsCustomEllipseItem(pos.x()-radius, pos.y()-radius, radius*2., radius*2.,

    item->setData(0,id);
    // QGraphicsEllipseItem inherits both from QGraphicsItem & QAbstractGraphicsShapeItem
    // this latter holds the setPen() method
    dynamic_cast<QAbstractGraphicsShapeItem*>(item)->setPen(QPen(pencolor,penwidth));
    return item;
}


QString Circle::type() const
{
    return "Circle";
}

Rectangle::Rectangle(QPointF p, double h, double w, QColor c, int penw) : Shape (p, c, penw), width(w),height(h)
{
}

Rectangle::Rectangle(const Rectangle& other) :Shape(other.pos, other.pencolor, other.penwidth), width(other.width),height(other.height) {
}

Shape* Rectangle::clone() const {
    return new Rectangle(*this);
}

QGraphicsItem* Rectangle::getGraphicsItem() const
{
    // construct Rect Item from the default surrounding QRectF (top-left corner)
    QGraphicsItem* item = new QGraphicsCustomRectItem(pos.x()-width/2., pos.y()-height/2., width, height,
                                                      pencolor, penwidth);
    item->setData(0,id);
    return item;
}


QString Rectangle::type() const
{
    return "Rectangle";
}

Square::Square(QPointF p, double a, QColor c, int penw) : Shape(p, c, penw), side(a)
{
}

Square::Square(const Square& other) : Shape(other.pos, other.pencolor, other.penwidth), side(other.side) {
}

Shape* Square::clone() const {
    return new Square(*this);
}

QGraphicsItem *Square::getGraphicsItem() const
{
    // construct Rect Item from the default surrounding QRectF (top-left corner)
    QGraphicsItem* item = new QGraphicsCustomRectItem(pos.x()-side/2., pos.y()-side/2., side, side,
                                                      pencolor,penwidth);
    item->setData(0,id);
    return item;
}


QString Square::type() const
{
    return "Square";
}
