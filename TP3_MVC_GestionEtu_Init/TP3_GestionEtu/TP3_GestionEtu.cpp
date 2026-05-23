#include "TP3_GestionEtu.h"
#include <QDir>

TP3_GestionEtu::TP3_GestionEtu(QWidget *parent)
    : QMainWindow(parent), promo(nullptr)
{
    ui.setupUi(this);

    // Create Promotion
    promo = new Promotion( QDir::currentPath()+"/../data/promoDUT.csv");

    // Create Views and add connectors

    // Handle Observers
}

TP3_GestionEtu::~TP3_GestionEtu(){
    delete promo;
}
