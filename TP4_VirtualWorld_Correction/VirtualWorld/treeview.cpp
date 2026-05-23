#include "treeview.h"

TreeView::TreeView(ShapeManager* sm, QTreeWidget* tw) : Observer(), shapeManager(sm), treeview(tw)
{
}

void TreeView::updateTreeChildren(const QList<Shape*> children, QTreeWidgetItem* item) {
    for (auto c : children) {
                QTreeWidgetItem* itemChild = new QTreeWidgetItem(item);
                itemChild->setText(0, QString::number(c->id));
                itemChild->setText(1, c->type());
                updateTreeChildren(c->getShapeList(),itemChild);
            }
}

void TreeView::updateView()
{
	// Clear Treeview
	treeview->clear();

	// Generate Data
	QStringList labels;
	labels << "id" << "type";
	treeview->setHeaderLabels(labels);

    // first level
    QList<Shape*> shapes = shapeManager->getShapes();
    for (Shape* shape : shapes)
	{
		QTreeWidgetItem* item = new QTreeWidgetItem(treeview);
		item->setText(0, QString::number(shape->id));
		item->setText(1, shape->type());

        // call method to handle children's levels recursively
        updateTreeChildren(shape->getShapeList(),item);
	}
}
