/***************************************************************************************
 * File: PPlotWidget.h
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Declaration of the PPlotWidget class and the PPlotSummary structure.
 *
 *    PPlotWidget provides a separate graphical window for displaying fatigue
 *    crack propagation results using Qt Charts.
 *
 *    The propagation graph displays:
 *       - X-axis: Number of loading cycles.
 *       - Y-axis: Relative crack depth (ai/B).
 *
 *    The propagation history may contain:
 *       - Semi-elliptical surface crack propagation.
 *       - Embedded elliptical crack propagation.
 *       - An embedded-to-surface transition followed by surface propagation.
 *
 *    In addition to the graph, the window displays a summary of the completed
 *    simulation, including the initial and final crack geometries, termination
 *    reason and relevant loading cycle counts.
 *
 * Notes:
 *    - Propagation data is supplied by PCrackSimulation.
 *    - PPlotWidget does not perform numerical crack propagation calculations.
 *    - The relative crack depth is calculated from the recorded crack dimensions
 *      and the supplied plate thickness.
 *    - The plotting window is independent of the simulation controller's lifetime.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
#ifndef PPLOTWIDGET_H
#define PPLOTWIDGET_H
#include <QWidget>
#include <vector>

#include "pfatiguecrack.h"

/****************************************************************************************
 * PPlotSummary
 *
 * Contains the information displayed alongside the propagation graph.
 *
 * The structure describes the completed simulation and is independent of
 * the crack objects and simulation controller.
 *
 * Members:
 *    initialCrack    - Crack geometry at the beginning of the simulation.
 *    finalCrack      - Crack geometry at the end of the simulation.
 *    endReason       - Reason for simulation termination.
 *    surfaceReached  - Indicates whether an embedded crack reached the plate surface.
 *    cyclesToSurface - Loading cycle at which the crack reached the surface.
 *    totalCycles     - Total number of accumulated loading cycles.
 *
 * For an embedded-to-surface transition, the number of cycles propagated
 * after reaching the surface is calculated as:
 *
 *    cyclesAfterSurface = totalCycles - cyclesToSurface
 *
 * For simulations without a transition, the transition-related information
 * is not applicable.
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
/****************************************************************************************
 * PPlotWidget
 *
 * Displays fatigue crack propagation history and final simulation information
 * in a separate, resizable window.
 *
 * The graph is generated using Qt Charts and represents the evolution of the
 * relative crack depth (ai/B) as a function of accumulated loading cycles.
 *
 * Both embedded and surface propagation phases are displayed in the same graph
 * when an embedded-to-surface transition occurs.
 *
 * The widget receives completed simulation data and does not depend on the
 * continued existence of the simulation controller.
 ****************************************************************************************/
class PPlotWidget : public QWidget
{
    Q_OBJECT

public:
    /************************************************************************************
    * Constructor
    *
    * Creates the propagation graph and displays the simulation summary.
    *
    * Parameters:
    *    history        - Recorded crack propagation values for each completed step.
    *    plateThickness - Plate thickness B used to calculate the relative crack depth.
    *    summary        - Final simulation information displayed above the graph.
    *    parent         - Optional parent widget.
    *
    * The supplied history and summary are used to construct the graphical
    * representation of the completed simulation.
    ************************************************************************************/
    explicit PPlotWidget(
       const std::vector<PFatigueCrack::PValuesPerCycle>& history,double plateThickness,const PPlotSummary& summary,QWidget* parent = nullptr);
};

#endif // PPLOTWIDGET_H
