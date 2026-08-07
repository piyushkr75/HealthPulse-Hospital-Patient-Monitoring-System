#include "VitalChartWidget.h"

#include <QChart>
#include <QChartView>
#include <QLabel>
#include <QLineSeries>
#include <QMargins>
#include <QPen>
#include <QPainter>
#include <QValueAxis>
#include <QVBoxLayout>

VitalChartWidget::VitalChartWidget(const QString &title,
                                   const QColor &lineColor,
                                   double minY,
                                   double maxY,
                                   QWidget *parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("vitalChartFrame"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(8);

    auto *titleLabel = new QLabel(title);
    titleLabel->setObjectName(QStringLiteral("vitalChartTitle"));

    m_series = new QLineSeries;
    m_series->setColor(lineColor);
    QPen pen(lineColor, 2.5);
    m_series->setPen(pen);

    m_chart = new QChart;
    m_chart->addSeries(m_series);
    m_chart->legend()->hide();
    m_chart->setBackgroundVisible(false);
    m_chart->setMargins(QMargins(4, 4, 4, 4));
    m_chart->setAnimationOptions(QChart::NoAnimation);

    m_axisX = new QValueAxis;
    m_axisX->setRange(0, kMaxPoints - 1);
    m_axisX->setLabelsVisible(false);
    m_axisX->setGridLineVisible(false);
    m_axisX->setMinorGridLineVisible(false);

    m_axisY = new QValueAxis;
    m_axisY->setRange(minY, maxY);
    m_axisY->setLabelFormat(QStringLiteral("%.0f"));
    m_axisY->setGridLineColor(QColor(QStringLiteral("#e2e8f0")));
    m_axisY->setMinorGridLineVisible(false);

    m_chart->addAxis(m_axisX, Qt::AlignBottom);
    m_chart->addAxis(m_axisY, Qt::AlignLeft);
    m_series->attachAxis(m_axisX);
    m_series->attachAxis(m_axisY);

    m_chartView = new QChartView(m_chart);
    m_chartView->setObjectName(QStringLiteral("vitalChartView"));
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setMinimumHeight(190);

    layout->addWidget(titleLabel);
    layout->addWidget(m_chartView, 1);
}

void VitalChartWidget::appendPoint(double value)
{
    m_points.append(value);
    if (m_points.size() > kMaxPoints) {
        m_points.removeFirst();
    }
    rebuildSeries();
}

void VitalChartWidget::rebuildSeries()
{
    if (!m_series || !m_axisX) {
        return;
    }

    m_series->clear();
    for (int i = 0; i < m_points.size(); ++i) {
        m_series->append(i, m_points.at(i));
    }

    const int upperX = qMax(kMaxPoints - 1, m_points.size() - 1);
    m_axisX->setRange(0, upperX);
}
