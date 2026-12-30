/***************************************************************************************
 * File: PCrackSimulation.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the fatigue crack simulation controller.
 *
 *    PCrackSimulation delegates propagation to a concrete fatigue crack
 *    object through the abstract PFatigueCrack interface.
 *
 *    The current implementation supports a single crack geometry
 *    throughout the simulation.
 *
 *    Future extensions will allow the controller to manage transitions
 *    between crack geometries, particularly when an embedded elliptical
 *    crack reaches the surface of the component.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
#include "pcracksimulation.h"
#include "pembeddedcrack.h"
#include <QDebug>

/****************************************************************************************
 * PCrackSimulation::PCrackSimulation()
 *
 * Initializes the simulation controller with an existing fatigue crack.
 *
 * The reference is stored without copying or taking ownership of the
 * crack object.
 *
 * The caller must ensure that the crack remains alive while the
 * controller is using it.
 ****************************************************************************************/
PCrackSimulation::PCrackSimulation(PFatigueCrack& crack)
    : initialCrack(crack),
    activeCrack(&crack)
{
}

bool PCrackSimulation::hasReachedSurface() const
{
    return surfaceReached;
}

long int PCrackSimulation::getSurfaceReachedCycle() const
{
    return surfaceReachedCycle;
}

/****************************************************************************************
 * PCrackSimulation::crackName()
 *
 * Returns the name of the currently active crack geometry.
 *
 * Uses polymorphism to obtain the name from the active crack object.
 * After an embedded-to-surface transition, the returned name changes
 * automatically from "Embedded Crack" to "Surface Crack".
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
 * PCrackSimulation::transitionToSurface()
 *
 * Creates a surface-crack model when an embedded elliptical crack
 * reaches the free surface.
 *
 * Transfers material, loading, critical values and current
 * propagation state.
 *
 * The original embedded crack remains owned by its input dialog.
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
 * PCrackSimulation::propagate()
 *
 * Controls the complete fatigue crack propagation simulation.
 *
 * The controller:
 *    - Initialises the original crack geometry.
 *    - Executes propagation steps through polymorphism.
 *    - Detects embedded-to-surface transitions.
 *    - Preserves cycle count and simulation state.
 *    - Handles cancellation and termination conditions.
 *    - Saves propagation data and notifies the UI.
 *
 * The original crack remains owned by its input dialog.
 * A surface crack created during transition is owned by PCrackSimulation.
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
