#include "virtualworld.h"
#include "controller.h"
#include <QButtonGroup>
#include <QColorDialog>
#include <QDebug>

VirtualWorld::VirtualWorld(QWidget *parent, ShapeManager* sm)
    : QMainWindow(parent), shapeManager(sm)
{
    ui.setupUi(this);
    //    setStyleSheet("background-color: lightyellow");

    // Paint View
    paintview = new PaintView(shapeManager);
    shapeManager->addObserver(paintview);
    ui.graphicsView->setScene(paintview);
    paintview->setParent(ui.graphicsView);

    // Tree View
    treeview = new TreeView(shapeManager, ui.treeWidget);
    shapeManager->addObserver(treeview);

    // Connect buttons
    connect(ui.Object_AddButton, &QPushButton::pressed, this, &VirtualWorld::addShape);
    connect(ui.Object_GroupButton, &QPushButton::pressed, paintview, &PaintView::groupShapes);
    connect(ui.Object_UnGroupButton, &QPushButton::pressed, paintview, &PaintView::unGroupShapes);
    connect(ui.Object_RemoveButton, &QPushButton::pressed, paintview, &PaintView::removeShapes);

    // Handling colors here
    connect(ui.Object_ColorButton, &QPushButton::pressed, this, &VirtualWorld::colorShape);
    // Adding a colored square as icon
    QPalette palette=ui.Object_ColorButton->palette();
    palette.setColor(QPalette::Button, QColor::fromRgb(QRandomGenerator::global()->generate()));
    ui.Object_ColorButton->setPalette(palette);

    // Handling Width here
    connect(ui.spinBox_Width, &QSpinBox::editingFinished, this, &VirtualWorld::widthShape);
}

VirtualWorld::~VirtualWorld()
{
    delete shapeManager;
}

void VirtualWorld::addShape()
{
    //now using a QButtonGroup defined in the ui
    //Automatically assigned ids are guaranteed to be negative, starting with -2
    ControllerAdd(shapeManager).control(ui.buttonGroup->checkedId(),
                                        ui.Object_ColorButton->palette().button().color(),
                                        ui.spinBox_Width->value());
    qDebug() << ui.buttonGroup->checkedButton()->text();

    /* old version
    QButtonGroup bg; //Automatically assigned ids are guaranteed to be negative, starting with -2
    bg.addButton(ui.radioButton_Circle); // -2
    bg.addButton(ui.radioButton_Square); // -3
    bg.addButton(ui.radioButton_Rectangle); // -4
    ControllerAdd(shapeManager).control(bg.checkedId());*/
}

void VirtualWorld::colorShape()
{
    QPalette palette=ui.Object_ColorButton->palette();
    QColor col = QColorDialog::getColor(palette.button().color(),this);
    if (!col.isValid())
        return;
    palette.setColor(QPalette::Button, col);
    ui.Object_ColorButton->setPalette(palette);

    // Get selection from paintview
    // and Call controller
    ControllerPenColor(shapeManager).control(paintview->getSelectedIds(),col);
}

void VirtualWorld::widthShape()
{
    int width = ui.spinBox_Width->value();
    // Get selection from paintview
    // and Call controller
    ControllerPenWidth(shapeManager).control(paintview->getSelectedIds(),width);
}
