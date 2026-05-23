#pragma once
#include "shapemanager.h"
#include "controller.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTreeWidget>


class PaintView : public QGraphicsScene, public Observer//: public QObject
{
    Q_OBJECT
private:
    ShapeManager* shapeManager;
    QPointF mousePos, mouseOrigin;
    QString toolbox;

public:
    PaintView(ShapeManager* = nullptr);

    void updateView() override;

protected:

    void drawForeground(QPainter* painter, const QRectF& rect) override;

public slots:
    QList<int> getSelectedIds() const;
    void mousePressEvent(QGraphicsSceneMouseEvent* mouseEvent) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* mouseEvent) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* mouseEvent) override;
    void groupShapes();
    void unGroupShapes();
    void removeShapes();
};
