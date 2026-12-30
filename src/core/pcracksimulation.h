/***************************************************************************************
 * File: PCrackSimulation.h
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Declaration of the fatigue crack propagation simulation controller.
 *
 *    PCrackSimulation coordinates fatigue crack propagation through the abstract
 *    PFatigueCrack interface, allowing different crack geometries to be handled
 *    polymorphically.
 *
 *    The current implementation supports:
 *       - Semi-elliptical surface crack propagation (PSurfaceCrack).
 *       - Embedded elliptical crack propagation (PEmbeddedCrack).
 *       - Automatic transition from embedded to surface crack propagation.
 *       - Recording of the complete propagation history.
 *       - Monitoring of simulation state and termination conditions.
 *
 *    When an embedded crack reaches the plate surface, the controller creates
 *    a corresponding surface crack, transfers the relevant physical parameters
 *    and propagation state, and continues the simulation using the new geometry.
 *
 * Key Responsibilities:
 *    - Maintain references to the initial and currently active crack objects.
 *    - Execute propagation steps through the active crack's virtual interface.
 *    - Detect and manage transitions between crack geometries.
 *    - Preserve propagation state and accumulated loading cycles.
 *    - Record propagation history for graphical representation.
 *    - Handle cancellation and simulation termination conditions.
 *    - Report intermediate and final results through the original crack's
 *      UI callback and output stream.
 *
 * Notes:
 *    - The initial crack remains owned by its configuration dialog.
 *    - The active crack pointer does not own the referenced object.
 *    - A surface crack created during transition is owned by PCrackSimulation.
 *    - The initial crack must remain valid throughout the simulation.
 *    - Numerical propagation calculations are performed by the crack classes.
 *    - Additional crack geometries may be supported in future versions.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
#ifndef PCRACKSIMULATION_H
#define PCRACKSIMULATION_H

#include <memory>
#include "pfatiguecrack.h"
#include "psurfacecrack.h"
#include <vector>
class PCrackSimulation
{
public:
    //Constructor. The controller stores a reference to the existing/current
    //crack object. Ownership remains with the caller
    explicit PCrackSimulation(PFatigueCrack& crack);
    // Starts the fatigue crack propagation simulation.
    void propagate();
    // Returns true if an embedded crack reached the plate surface.
    bool hasReachedSurface() const;
    // Returns the cycle at which the embedded crack reached the surface.
    // Returns zero if no transition occurred.
    long int getSurfaceReachedCycle() const;

    // Returns the name of the currently active crack geometry.
    QString crackName() const;

    /************************************************************************************
     * getPropagationHistory
     *
     * Provides read-only access to the recorded propagation history.
     *
     * The history contains the initial geometry and subsequent propagation values,
     * including both embedded and surface phases when a transition occurs.
     *
     * The returned reference remains valid only while the controller exists
     * and the history is not modified.
     ************************************************************************************/
    const std::vector<PFatigueCrack::PValuesPerCycle>& getPropagationHistory() const
    {
        return propagationHistory;
    }

private:
    // Original crack, owned by its input dialog
    PFatigueCrack& initialCrack;

    // Pointer to the currently active crack.
    // Initially refers to initialCrack and may later refer to transitionedCrack.
    // This pointer does not own the crack object.
    PFatigueCrack* activeCrack = nullptr;

    // Surface crack created when an embedded crack reaches the plate surface.
    // Owned by PCrackSimulation and released automatically.
    std::unique_ptr<PSurfaceCrack> transitionedCrack;
    // Propagation values recorded for graphical representation.
    // Includes the initial point and both phases of a geometry transition.
    std::vector<PFatigueCrack::PValuesPerCycle> propagationHistory;
    // Indicates whether an embedded-to-surface transition occurred.
    bool surfaceReached = false;
    // Loading cycle at which the embedded crack reached the plate surface.
    // Zero indicates that no transition has been recorded.
    long int surfaceReachedCycle = 0;
    /************************************************************************************
     * transitionToSurface
     *
     * Creates and activates a surface crack when the active embedded crack
     * reaches the plate surface.
     *
     * Transfers the relevant physical parameters and propagation state while
     * preserving the accumulated cycle count.
     *
     * Returns true if the transition succeeds, false otherwise.
     ************************************************************************************/
    bool transitionToSurface();

};

#endif // PCRACKSIMULATION_H
