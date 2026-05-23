#pragma once
#include "shapemanager.h"
#include "controller.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTreeWidget>

class TreeView : public Observer
{
private:
    ShapeManager* shapeManager;
    QTreeWidget* treeview;
    void updateTreeChildren(const QList<Shape*> listShapes, QTreeWidgetItem* item);
public:
    TreeView(ShapeManager* = nullptr, QTreeWidget* = nullptr);

    void updateView() override;
};
