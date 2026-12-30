#ifndef PPLOTWIDGET_H
#define PPLOTWIDGET_H
#include <QWidget>
#include <vector>

#include "pfatiguecrack.h"

/****************************************************************************************
 * PPlotWidget
 *
 * Displays fatigue crack propagation history in a separate window.
 *
 * X-axis: Number of loading cycles
 * Y-axis: Current crack dimension ai / plate thickness B
 *
 * The history may contain both embedded and surface crack propagation.
 ****************************************************************************************/
struct PPlotSummary
{
    QString initialCrack;
    QString finalCrack;
    QString endReason;

    bool surfaceReached = false;

    long int cyclesToSurface = 0;
    long int totalCycles = 0;
};

class PPlotWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PPlotWidget(
        const std::vector<PFatigueCrack::PValuesPerCycle>& history,double plateThickness,const PPlotSummary& summary,QWidget* parent = nullptr);
};

#endif // PPLOTWIDGET_H
