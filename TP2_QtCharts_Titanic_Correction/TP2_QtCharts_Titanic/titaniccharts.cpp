#include "titaniccharts.h"
#include "ui_titanic.h"

#include <QFileDialog>
/**
 * @file
 * @brief An elaborate application to discover Qt Charts facilities.
 * @author F. Jaillet
 * @date 18/10/2022
 *
 * This application will display data on passengers of the Titanic
 * Changing view on selecting item in a menu or toolbar.
 *
*/

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
QT_CHARTS_USE_NAMESPACE
QT_USE_NAMESPACE
#endif

TitanicCharts::TitanicCharts(const QString& filename, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Titanic),
    currentFile(filename)
{
    ui->setupUi(this);

    readList(); // data initialization

    connect(ui->actionRatioHF, &QAction::triggered, this, &TitanicCharts::selectPieChart);
    connect(ui->actionCategorie, &QAction::triggered, this, &TitanicCharts::selectBarChart);
    connect(ui->actionAgeCategorie, &QAction::triggered, this, &TitanicCharts::selectMultiBarChart);
    connect(ui->actionRafraichir, &QAction::triggered, this, &TitanicCharts::showChart);

    //trigger first chart
    selectedAction = ui->actionRatioHF;
    selectedAction->trigger();
    ui->actionRafraichir->trigger();
}

TitanicCharts::~TitanicCharts()
{
    delete ui;
}

/**
 * @brief TitanicCharts::readList
 * will open a Dialog to get a dbf File path, if necessary
 * and store passenger's information into dbf, a Data instance
 * @sa Data
 */
void TitanicCharts::readList() {
    if (currentFile.isEmpty())
        currentFile = QFileDialog::getOpenFileName(this, "Open the .dbf file", QDir::currentPath(), "dbf Files (*.dbf)");
    dbf.readList(currentFile);
}

/**
 * @brief TitanicCharts::showPieChart
 * selection that will show the Male/Female ratoi as Pie chart
 * starts to set the build strategy in chartview
 * and later use chartview Strategy to construct the appropriate chart
 *
 * @note (1) the use of unique_ptr (and std::move)
 * to avoid memory leak. Deleted when out of scope
 *
 */
void TitanicCharts::selectPieChart() {

    setSelectedAction(ui->actionRatioHF);
    setChartView(std::make_unique<PieChartView>());
//    setCentralWidget( chartview->getChartView(dbf));
}

/**
 * @brief TitanicCharts::showBarChart
 * selection that will show survivors by categories
 * @sa TitanicCharts::showPieChart
 */
void TitanicCharts::selectBarChart() {

    setSelectedAction(ui->actionCategorie);
    setChartView(std::make_unique<BarChartView>());
//    setCentralWidget( chartview->getChartView(dbf));
}

/**
 * @brief TitanicCharts::showMultiBarChart
 * selection that will show 4 Views with different statistics
 * @sa TitanicCharts::showPieChart
 */
void TitanicCharts::selectMultiBarChart() {

    setSelectedAction(ui->actionAgeCategorie);
    setChartView(std::make_unique<MultiChartView>());
//    setCentralWidget( chartview->getChartView(dbf));
}

/**
 * @brief TitanicCharts::showChart
 *
 */
void TitanicCharts::showChart() {

    setCentralWidget( chartview->getChartView(dbf));
    ui->toolBar->widgetForAction(selectedAction)->setStyleSheet("background-color: green");
}

void TitanicCharts::setSelectedAction(QAction *s) {
    ui->toolBar->widgetForAction(selectedAction)->setStyleSheet("");
    selectedAction=s;
    ui->toolBar->widgetForAction(selectedAction)->setStyleSheet("background-color: yellow");
}
