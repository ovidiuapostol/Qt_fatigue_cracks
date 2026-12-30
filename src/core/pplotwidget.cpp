#include "pplotwidget.h"

#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <QVBoxLayout>
#include <QPainter>

#include <algorithm>
#include <cmath>

#include <QLabel>

PPlotWidget::PPlotWidget(
    const std::vector<PFatigueCrack::PValuesPerCycle>& history,
    double plateThickness,
    const PPlotSummary& summary,
    QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Fatigue Crack Propagation Results");
    resize(900, 600);

    auto* layout = new QVBoxLayout(this);

    QString transitionText = "Native";

    if (summary.surfaceReached)
    {
        const long int cyclesAfterSurface =
            summary.totalCycles - summary.cyclesToSurface;

        transitionText =
            QString("Cycles to surface: %1    "
                    "Cycles after surface: %2")
                .arg(summary.cyclesToSurface)
                .arg(cyclesAfterSurface);
    }

    QString information =
        QString(
            "Initial crack: %1\n"
            "Final crack: %2\n"
            "Termination: %3\n"
            "Total cycles: %4\n"
            "%5"
            )
            .arg(summary.initialCrack)
            .arg(summary.finalCrack)
            .arg(summary.endReason)
            .arg(summary.totalCycles)
            .arg(transitionText);

    auto* informationLabel = new QLabel(information, this);

    informationLabel->setAlignment(Qt::AlignLeft);
    informationLabel->setContentsMargins(12, 8, 12, 8);

    layout->addWidget(informationLabel);
    auto* series = new QtCharts::QLineSeries();

    double maxCycle = 0.0;
    double minRatio = 0.0;
    double maxRatio = 0.0;
    bool firstPoint = true;

    // Build propagation curve from simulation history
    if (plateThickness > 0.0)
    {
        for (const auto& values : history)
        {
            const double x = static_cast<double>(values.NrCycle);
            const double y = values.ai / plateThickness;

            if (!std::isfinite(x) || !std::isfinite(y))
                continue;

            series->append(x, y);

            maxCycle = std::max(maxCycle, x);

            if (firstPoint)
            {
                minRatio = y;
                maxRatio = y;
                firstPoint = false;
            }
            else
            {
                minRatio = std::min(minRatio, y);
                maxRatio = std::max(maxRatio, y);
            }
        }
    }

    // Create chart
    auto* chart = new QtCharts::QChart();

    chart->addSeries(series);
    chart->setTitle("Fatigue Crack Propagation Results");
    chart->legend()->hide();

    // Horizontal axis: number of cycles
    auto* axisX = new QtCharts::QValueAxis();
    axisX->setTitleText("Number of cycles");
    axisX->setLabelFormat("%.0f");
    axisX->setRange(0.0, std::max(1.0, maxCycle));

    // Vertical axis: ai / B
    auto* axisY = new QtCharts::QValueAxis();
    axisY->setTitleText("ai / B");
    axisY->setLabelFormat("%.3f");

    if (firstPoint)
    {
        axisY->setRange(0.0, 1.0);
    }
    else
    {
        double padding = (maxRatio - minRatio) * 0.1;

        if (padding <= 0.0)
            padding = std::max(0.01, std::abs(maxRatio) * 0.1);

        axisY->setRange(
            minRatio - padding,
            maxRatio + padding
            );
    }

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    // Display chart
    auto* chartView = new QtCharts::QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(chartView);
}
