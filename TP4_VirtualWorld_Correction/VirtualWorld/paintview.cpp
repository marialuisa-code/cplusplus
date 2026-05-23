#include "paintview.h"
#include <QGraphicsItem>
#include <QGraphicsSceneMouseEvent>

PaintView::PaintView( ShapeManager* sm) : QGraphicsScene(), Observer(), shapeManager(sm)
{
//    setBackgroundBrush(Qt::yellow);
}

void PaintView::drawForeground(QPainter* painter, const QRectF& rect)
{
    Q_UNUSED(rect)

    if (toolbox.isEmpty()) return;

    QGraphicsView* gv = (QGraphicsView*)this->parent();

    QPointF p1 = gv->mapToScene(QPoint(10, 10));

    painter->save();

    painter->setBrush(QBrush(QColor(229,255,204)));
    painter->setPen(Qt::black);

    painter->drawRect(p1.x() + 10, p1.y() + 10, toolbox.size() * 10, 20);
    painter->drawText(int(p1.x() + 14), int(p1.y() + 12), toolbox.size() * 10, 20, Qt::AlignLeft, toolbox);

    painter->restore();

    painter->save();
    for (QGraphicsItem* item : selectedItems())
    {
        QRectF itemRect = item->sceneBoundingRect();
        QPen pen(Qt::red,3);
        painter->setPen(pen);
        painter->drawRect(itemRect);
    }
    painter->restore();

}

void PaintView::updateView()
{
    // Clear
    clear();

    // Get models
    QVector<Shape*> shapes = shapeManager->getShapes();

    for (Shape* shape : shapes)
    {
        QGraphicsItem* item = shape->getGraphicsItem();
        item->setAcceptDrops(true);
        item->setFlag(QGraphicsItem::ItemIsSelectable);
        addItem(item);
    }

    update();
}

QList<int> PaintView::getSelectedIds() const {
    QList<int> selectedIds;
    for (QGraphicsItem *item:selectedItems())
    {
        QVariant variant = item->data(0);
        int id = variant.toInt();
        selectedIds.append(id);
    }
    return selectedIds;
}

void PaintView::mousePressEvent(QGraphicsSceneMouseEvent* mouseEvent)
{
    if (mouseEvent->button() == Qt::LeftButton)
    {
        mouseOrigin = mouseEvent->scenePos();
        mousePos = mouseEvent->scenePos();
        toolbox = "mousePressEvent (" + QString::number(mousePos.x()) + "," + QString::number(mousePos.y()) + ")";

        if (!(mouseEvent->modifiers() & Qt::ShiftModifier)) {
            for (auto s : items(mousePos)) {
                if (s->parentItem() == nullptr) // if in a Group, only handle top item
                {
                    s->setSelected(!s->isSelected());
                    s->setOpacity( 1.1-s->opacity()); //assuming default opacity=1. switch from 1. to 0.1, and conversely
                }
            }
        }

//        qDebug() << "items" << items();
//        qDebug() << __FUNCTION__ << selectedItems();
    }

    update();
}

void PaintView::mouseMoveEvent(QGraphicsSceneMouseEvent* mouseEvent)
{
    if ( selectedItems().size() > 0 && (mouseEvent->buttons() & Qt::LeftButton)
         && (mouseEvent->modifiers() & Qt::ShiftModifier) )
    {
        QPointF mousePosNew = mouseEvent->scenePos();

        toolbox = "mouseMoveEvent (" + QString::number(mousePosNew.x()) + "," + QString::number(mousePosNew.y()) + ")";
        QPointF mouseD = mousePosNew - mousePos;
        for (QGraphicsItem* item : selectedItems())
        {
            item->setCursor(QCursor(Qt::ClosedHandCursor));
            item->moveBy(mouseD.x(), mouseD.y());
        }
        mousePos = mousePosNew;
    }

    update();
}

void PaintView::mouseReleaseEvent(QGraphicsSceneMouseEvent* mouseEvent)
{
    toolbox = "mouseReleaseEvent";

    if ((mouseEvent->modifiers() & Qt::ShiftModifier))
    {
        // Get selection from paintview,
        // Compute displacement
        // and Call Controller to modify the model
        ControllerMoveShape(shapeManager).control(getSelectedIds(),mouseEvent->scenePos()-mouseOrigin);
        for (QGraphicsItem* item : selectedItems())
        {
            item->setCursor(QCursor(Qt::ArrowCursor));
            // item->setSelected(false);
        }
        clearSelection();
    }

    update();
}

void PaintView::groupShapes()
{
    // Get selection from paintview
    // and Call controller
    ControllerGroupShapes(shapeManager).control(getSelectedIds());
//    clearSelection();
}

void PaintView::unGroupShapes()
{
    // Get selection from paintview
    // and Call controller
    ControllerUnGroupShapes(shapeManager).control(getSelectedIds());
    clearSelection();
}

void PaintView::removeShapes()
{
    // Get selection from paintview
    // and Call controller
    ControllerRemoveShapes(shapeManager).control(getSelectedIds());
    clearSelection();
}
