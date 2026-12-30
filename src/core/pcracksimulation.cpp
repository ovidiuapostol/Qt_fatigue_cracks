/***************************************************************************************
 * File: PCrackSimulation.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the fatigue crack propagation simulation controller.
 *
 *    PCrackSimulation coordinates the propagation process through the abstract
 *    PFatigueCrack interface, allowing different crack geometries to be handled
 *    polymorphically.
 *
 *    The current implementation supports:
 *       - Semi-elliptical surface crack propagation.
 *       - Embedded elliptical crack propagation.
 *       - Automatic transition from embedded to surface crack propagation.
 *       - Recording of the complete propagation history.
 *       - Monitoring of simulation state and termination conditions.
 *       - Reporting propagation results to the user interface.
 *
 *    When an embedded crack reaches the plate surface, the controller creates
 *    a corresponding surface crack, transfers the relevant physical parameters
 *    and propagation state, and continues the simulation using the new geometry.
 *
 *    The propagation history contains both embedded and surface crack phases,
 *    including the transition cycle, allowing graphical representation of the
 *    complete propagation process.
 *
 * Notes:
 *    - The initial crack remains owned by its configuration dialog.
 *    - PCrackSimulation owns only the surface crack created during a transition.
 *    - Propagation calculations are performed by the active crack object.
 *    - The controller manages simulation flow, state transitions and termination.
 *    - Output and UI notifications are maintained through the original crack.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
#include "pcracksimulation.h"
#include "pembeddedcrack.h"
#include <QDebug>

/****************************************************************************************
 * PCrackSimulation::PCrackSimulation
 *
 * Initializes the simulation controller with an existing fatigue crack.
 *
 * The supplied crack becomes both the initial crack and the active crack
 * at the beginning of the simulation.
 *
 * The controller stores a reference to the initial crack and a non-owning
 * pointer to the currently active crack.
 *
 * Ownership of the initial crack remains with the caller.
 ****************************************************************************************/
PCrackSimulation::PCrackSimulation(PFatigueCrack& crack)
    : initialCrack(crack),
    activeCrack(&crack)
{
}
/****************************************************************************************
 * PCrackSimulation::hasReachedSurface
 *
 * Returns true if an embedded crack has reached the plate surface during
 * the current simulation.
 *
 * For native surface cracks, the transition flag remains false.
 ****************************************************************************************/
bool PCrackSimulation::hasReachedSurface() const
{
    return surfaceReached;
}

long int PCrackSimulation::getSurfaceReachedCycle() const
{
    return surfaceReachedCycle;
}

/****************************************************************************************
 * PCrackSimulation::crackName
 *
 * Returns the name of the currently active crack geometry.
 *
 * The name is obtained polymorphically from the active PFatigueCrack object.
 *
 * Following an embedded-to-surface transition, the returned name changes
 * automatically from "Embedded Crack" to "Surface Crack".
 *
 * Returns "Unknown Crack" if no active crack is available.
 ****************************************************************************************/
QString PCrackSimulation::crackName() const
{
    QString name = "Unknown Crack";

    if (activeCrack != nullptr)
    {
        name = activeCrack->crackName();
    }

    return name;
}

/****************************************************************************************
 * PCrackSimulation::transitionToSurface
 *
 * Creates and activates a surface crack when the currently active embedded
 * crack reaches the plate surface.
 *
 * The method:
 *    - Verifies that the active crack is an embedded crack.
 *    - Creates a new PSurfaceCrack object.
 *    - Transfers material properties, loading conditions and critical values.
 *    - Transfers plate dimensions and current crack geometry.
 *    - Preserves the accumulated loading cycles and propagation state.
 *    - Clears the ligament value, which is not applicable to surface cracks.
 *    - Replaces the active crack with the newly created surface crack.
 *
 * Ownership:
 *    - The original embedded crack remains owned by its configuration dialog.
 *    - The newly created surface crack is owned by PCrackSimulation.
 *
 * Returns:
 *    true  - Surface crack successfully created and activated.
 *    false - The active crack is not an embedded crack.
 *
 * Note:
 *    The current geometry conversion preserves the crack dimensions directly.
 ****************************************************************************************/
bool PCrackSimulation::transitionToSurface()
{
    bool success = false;

    PEmbeddedCrack* embedded =
        dynamic_cast<PEmbeddedCrack*>(activeCrack);

    if (embedded != nullptr)
    {
        auto surface = std::make_unique<PSurfaceCrack>();

        // Transfer common physical parameters
        surface->Set_material(embedded->Get_material());
        surface->Set_loading(embedded->Get_loading());
        surface->Set_critic_values(embedded->Get_critic_values());

        // Transfer plate dimensions
        surface->Set_plate_thicknes(
            embedded->Get_plate_thickness()
            );

        surface->Set_plate_width(
            embedded->Get_plate_width()
            );

        // Transfer current geometry (temporary conversion)
        surface->Set_axis_a(embedded->current_value.ai);
        surface->Set_axis_c(embedded->current_value.ci);

        // Preserve current propagation state
        surface->current_value = embedded->current_value;

        // Ligament no longer applies to a surface crack
        surface->current_value.pi = std::nullopt;

        // Activate surface-crack model
        transitionedCrack = std::move(surface);
        activeCrack = transitionedCrack.get();

        success = true;
    }

    return success;
}

/****************************************************************************************
 * PCrackSimulation::propagate
 *
 * Executes the complete fatigue crack propagation simulation.
 *
 * Initialization:
 *    - Resets the active crack to the original configured crack.
 *    - Releases any surface crack created during a previous transition.
 *    - Resets transition information and propagation history.
 *    - Initializes the original crack geometry and loading cycle count.
 *    - Sets the simulation state to Running.
 *
 * Propagation:
 *    - Checks for user cancellation before each propagation step.
 *    - Executes propagation steps polymorphically through the active crack.
 *    - Records propagation values for graphical representation.
 *    - Writes propagation results to the original output file.
 *    - Reports intermediate results through the original UI callback.
 *
 * Geometry transition:
 *    - Detects when an embedded crack reaches the plate surface.
 *    - Records the transition cycle.
 *    - Creates and activates the corresponding surface crack.
 *    - Preserves the accumulated cycle count.
 *    - Records the surface geometry at the transition cycle.
 *    - Continues propagation using the surface crack model.
 *
 * Termination:
 *    - Handles cancellation, invalid conditions, insufficient stress,
 *      critical crack dimensions and unstable propagation.
 *    - Copies the final propagation values to the original crack.
 *    - Closes the output file.
 *    - Sets the simulation state to Finished.
 *    - Sends the final results and termination reason to the UI.
 *
 * Ownership:
 *    - The initial crack remains owned by its configuration dialog.
 *    - A surface crack created during transition is owned by PCrackSimulation.
 ****************************************************************************************/
 void PCrackSimulation::propagate()
 {
     // Reset controller state
     activeCrack = &initialCrack;
     transitionedCrack.reset();

     surfaceReached = false;
     surfaceReachedCycle = 0;

     // Initialise geometry according to the original crack type
     activeCrack->initializeCurrentGeometry();
     activeCrack->current_value.NrCycle = 0;
     propagationHistory.clear();

     // Record initial geometry
     propagationHistory.push_back(activeCrack->current_value);
     // Initialise simulation state
     initialCrack.state = SimulationState::Running;
     initialCrack.endReason = EndReason::Unknown;
     initialCrack.stopRequested.store(false);

     PropagationStepResult result = PropagationStepResult::Continue;

     // Check output file validity
     if (!initialCrack.Get_output_file())
     {
         initialCrack.endReason = EndReason::FileError;
     }
     else
     {
         bool running = true;
         while (running)
         {
            // Check cancellation through the original crack
            if (initialCrack.stopRequested.load())
            {
               initialCrack.endReason = EndReason::UserCanceled;
               running = false;
               continue;
            }

            // Execute one propagation step using polymorphism
            result = activeCrack->propagateStep();
            qDebug() << "Step result:" << static_cast<int>(result)
                     << "Cycles:" << activeCrack->current_value.NrCycle
                     << "Ligament:"
                     << (activeCrack->current_value.pi.has_value()
                             ? *activeCrack->current_value.pi
                             : -1.0);

            // Save and update UI after completed propagation steps
            if (result == PropagationStepResult::Continue ||
                result == PropagationStepResult::SurfaceReached ||
                result == PropagationStepResult::CriticalDimensionsReached ||
                result == PropagationStepResult::UnstablePropagation)
                {
                    propagationHistory.push_back(activeCrack->current_value);
                    // Always use the original output stream
                    activeCrack->current_value.Save(initialCrack.Get_output_file());

                    // Always use the original UI callback
                    if (initialCrack.uiCallback)
                    {
                        initialCrack.uiCallback(
                            activeCrack->current_value,
                            initialCrack.state,
                            initialCrack.endReason
                            );
                    }
                }

            // Process propagation result
            switch (result)
            {
                case PropagationStepResult::Continue:
                    break;

                case PropagationStepResult::SurfaceReached:
                {
                    // Record the embedded-to-surface transition
                    surfaceReached = true;

                    surfaceReachedCycle = activeCrack->current_value.NrCycle;

                    qDebug() << "Embedded crack reached surface at cycle:"
                             << surfaceReachedCycle;

                    // Create and activate the surface-crack model
                    if (!transitionToSurface())
                    {
                        initialCrack.endReason = EndReason::InvalidConditions;
                        running = false;
                    }
                    else
                    {
                        // Record the new surface geometry at the same cycle count
                        propagationHistory.push_back(activeCrack->current_value);
                    }

                    // If transition succeeds, continue the loop
                    break;
                }

                case PropagationStepResult::InvalidConditions:
                    initialCrack.endReason = EndReason::InvalidConditions;
                    running = false;
                    break;

                case PropagationStepResult::StressTooSmall:
                    initialCrack.endReason = EndReason::StressToSmall;
                    running = false;
                    break;

                case PropagationStepResult::CriticalDimensionsReached:
                    initialCrack.endReason = EndReason::AdmisibleDimmensionReached;
                    running = false;
                    break;

                case PropagationStepResult::UnstablePropagation:
                    initialCrack.endReason = EndReason::InstablePropagation;
                    running = false;
                    break;
                }
            }
        }

        // Preserve final propagation values in the original crack
        initialCrack.current_value = activeCrack->current_value;

        // Close the output file once, after the complete simulation
        initialCrack.Get_output_file().close();

        // Mark the complete simulation as finished
        initialCrack.state = SimulationState::Finished;

        // Final UI notification
        if (initialCrack.uiCallback)
        {
            initialCrack.uiCallback(
                initialCrack.current_value,
                initialCrack.state,
                initialCrack.endReason
                );
        }
}
