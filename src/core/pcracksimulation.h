/***************************************************************************************
 * File: PCrackSimulation.h
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Simulation controller for fatigue crack propagation.
 *
 *    PCrackSimulation provides an interface between the application
 *    (Qt user interface) and the fatigue crack propagation models.
 *
 *    The controller operates on the abstract PFatigueCrack base class,
 *    allowing different crack geometries to be simulated through
 *    polymorphism.
 *
 *    Currently supported:
 *       - Semi-elliptical surface cracks (PSurfaceCrack)
 *
 *    Planned extensions:
 *       - Embedded elliptical cracks (PEmbeddedCrack)
 *       - Transition from embedded to surface crack propagation
 *       - Additional crack geometries
 *
 * Key Responsibilities:
 *    - Maintain a reference to the active fatigue crack object.
 *    - Start propagation using the crack's virtual propagate() method.
 *    - Provide a common interface for different crack geometries.
 *
 * Notes:
 *    - The controller does not own the crack object.
 *    - The referenced crack must remain valid during the simulation.
 *    - Mathematical calculations are performed by the crack classes.
 *    - Future versions may manage crack ownership and transitions
 *      between different crack geometries.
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
    bool hasReachedSurface() const;
    long int getSurfaceReachedCycle() const;
    QString crackName() const;

    const std::vector<PFatigueCrack::PValuesPerCycle>& getPropagationHistory() const
    {
        return propagationHistory;
    }

private:
    // Original crack, owned by its input dialog
    PFatigueCrack& initialCrack;

    // Currently active crack, non-owning pointer
    PFatigueCrack* activeCrack = nullptr;

    // Surface crack created after an embedded-to-surface transition
    std::unique_ptr<PSurfaceCrack> transitionedCrack;

    std::vector<PFatigueCrack::PValuesPerCycle> propagationHistory;

    bool surfaceReached = false;
    long int surfaceReachedCycle = 0;

    bool transitionToSurface();

};

#endif // PCRACKSIMULATION_H
