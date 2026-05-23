#ifndef ABSTRACT_CHART_VIEW_H
#define ABSTRACT_CHART_VIEW_H

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QLegend>
#include <QtCharts/QBarCategoryAxis>
#include <QHorizontalBarSeries>
#include <QHorizontalStackedBarSeries>
#include <QtCharts/QValueAxis>
#include <QtWidgets/QGridLayout>
#include "data.h"

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
QT_CHARTS_USE_NAMESPACE
QT_USE_NAMESPACE
#endif

/**
 * @brief The AbstractChartView class to handle strategy
 * @author Fabrice Jaillet
 * @sa  PieChartView, BarChartView, MultiChartView
 */
class AbstractChartView : public QObject
{
public:
    AbstractChartView() {}
    virtual ~AbstractChartView() = default;
    /**
     * @brief getChartView
     * @param dbf: the data to be displayed (read from file)
     * @return a QWidget, containing the ChartView
     */
    virtual QWidget* getChartView(const Data& dbf) const =0;
};

/**
 * @brief The PieChartView class
 * @sa  AbstractChartView
 */
class PieChartView : public AbstractChartView
{
    Q_OBJECT
public:
    PieChartView() :AbstractChartView() { qDebug() << "[+] PieChartView";}
    ~PieChartView() { qDebug() << "[-] PieChartView";}
    virtual QWidget* getChartView(const Data& dbf) const override;
private slots:
    void hoveredSliceDecoration(QPieSlice *slice,bool state);

};

/**
 * @brief The BarChartView class
 * @sa  AbstractChartView
 */
class BarChartView : public AbstractChartView
{
public:
    BarChartView() :AbstractChartView()  { qDebug() << "[+] BarChartView";}
    ~BarChartView() { qDebug() << "[-] BarChartView";}
    virtual QWidget* getChartView(const Data& dbf) const override;
};

/**
 * @brief The MultiChartView class
 * @sa  AbstractChartView
 */
class MultiChartView : public AbstractChartView
{
public:
    MultiChartView() :AbstractChartView()  { qDebug() << "[+] MultiChartView";}
    ~MultiChartView() { qDebug() << "[-] MultiChartView";}
    virtual QWidget* getChartView(const Data& dbf) const override;
};

#endif // ABSTRACT_CHART_VIEW_H
