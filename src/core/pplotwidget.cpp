/***************************************************************************************
 * File: PPlotWidget.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the graphical fatigue crack propagation results window.
 *
 *    PPlotWidget displays the propagation history of a completed fatigue crack
 *    simulation using Qt Charts.
 *
 *    The graph represents:
 *       - X-axis: Accumulated number of loading cycles.
 *       - Y-axis: Relative crack depth (ai/B).
 *
 *    The propagation history may contain:
 *       - Semi-elliptical surface crack propagation.
 *       - Embedded elliptical crack propagation.
 *       - Embedded crack propagation followed by surface crack propagation.
 *
 *    When an embedded crack reaches the plate surface, both propagation phases
 *    are displayed in the same graph, allowing the change in propagation
 *    behaviour to be observed.
 *
 *    The window also displays a summary of the completed simulation:
 *       - Initial and final crack geometries.
 *       - Simulation termination reason.
 *       - Total accumulated loading cycles.
 *       - Cycles required to reach the surface, when applicable.
 *       - Cycles propagated after reaching the surface.
 *
 * Key Responsibilities:
 *    - Convert recorded crack dimensions into relative crack depth values.
 *    - Construct the propagation curve from the supplied simulation history.
 *    - Determine appropriate axis ranges.
 *    - Display the propagation graph using Qt Charts.
 *    - Present the final simulation summary.
 *
 * Notes:
 *    - The propagation history is supplied by PCrackSimulation.
 *    - PPlotWidget does not perform numerical crack propagation calculations.
 *    - The graph is constructed from completed simulation data.
 *    - The plotting window is independent of the simulation controller's lifetime.
 *    - Qt Charts manages the graphical representation and rendering.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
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
/****************************************************************************************
 * PPlotWidget::PPlotWidget
 *
 * Constructs a graphical window for displaying completed crack propagation results.
 *
 * Parameters:
 *    history        - Recorded propagation values for each completed simulation step.
 *    plateThickness - Plate thickness B used to calculate the relative crack depth.
 *    summary        - Final simulation information displayed above the graph.
 *    parent         - Optional parent widget.
 *
 * Initialization:
 *    - Sets the window title and initial size.
 *    - Creates a vertical layout for the summary and graph.
 *    - Formats the final simulation information.
 *    - Creates a line series containing the propagation history.
 *    - Configures the chart, axes and rendering options.
 *
 * The complete graph is constructed during initialization.
 ****************************************************************************************/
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

    // Prepare transition information for the simulation summary.
    // Native surface cracks and simulations without a transition display "Native".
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
    // Format the final simulation results for display above the propagation graph.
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

    // Create the summary label and add it to the window layout.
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
    // Convert the recorded propagation history into graph coordinates.
    //
    // X = accumulated loading cycles.
    // Y = current crack depth ai divided by plate thickness B.
    //
    // Track the minimum and maximum ratios to determine the vertical axis range.
    // Invalid numerical values are excluded from the plotted series.
    if (plateThickness > 0.0)
    {
        for (const auto& values : history)
        {
            const double x = static_cast<double>(values.NrCycle);
            const double y = values.ai / plateThickness;

            if (!std::isfinite(x) || !std::isfinite(y))
                continue;
            // Append the current propagation point to the line series.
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

    // Create the Qt chart and attach the propagation series.
    // The legend is hidden because only one continuous propagation curve is displayed.
    auto* chart = new QtCharts::QChart();

    chart->addSeries(series);
    chart->setTitle("Fatigue Crack Propagation Results");
    chart->legend()->hide();

    // Configure the horizontal axis for accumulated loading cycles.
    // The range starts at zero and extends to the maximum recorded cycle count.
    auto* axisX = new QtCharts::QValueAxis();
    axisX->setTitleText("Number of cycles");
    axisX->setLabelFormat("%.0f");
    axisX->setRange(0.0, std::max(1.0, maxCycle));

    // Configure the vertical axis for relative crack depth (ai/B).
    // The axis range is calculated from the recorded propagation values.
    // Additional padding is included to prevent the curve from touching
    // the upper and lower chart boundaries.
    auto* axisY = new QtCharts::QValueAxis();
    axisY->setTitleText("ai / B");
    axisY->setLabelFormat("%.3f");
    // Use a default axis range when no valid propagation points are available.
    if (firstPoint)
    {
        axisY->setRange(0.0, 1.0);
    }
    else
    {
        // Add 10% padding around the observed range.
        // Use a minimum padding when all recorded ratios are identical.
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

    // Create the chart view with antialiased rendering and add it to the layout.
    // Qt manages the chart view's size when the plotting window is resized.
    auto* chartView = new QtCharts::QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(chartView);
}
