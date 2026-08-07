#ifndef VITALCHARTWIDGET_H
#define VITALCHARTWIDGET_H

#include <QFrame>
#include <QColor>
#include <QString>
#include <QVector>

class QChart;
class QChartView;
class QLineSeries;
class QValueAxis;

class VitalChartWidget : public QFrame
{
    Q_OBJECT

public:
    explicit VitalChartWidget(const QString &title,
                              const QColor &lineColor,
                              double minY,
                              double maxY,
                              QWidget *parent = nullptr);

    void appendPoint(double value);

private:
    void rebuildSeries();

    QChart *m_chart = nullptr;
    QChartView *m_chartView = nullptr;
    QLineSeries *m_series = nullptr;
    QValueAxis *m_axisX = nullptr;
    QValueAxis *m_axisY = nullptr;
    QVector<double> m_points;
    static constexpr int kMaxPoints = 30;
};

#endif // VITALCHARTWIDGET_H
