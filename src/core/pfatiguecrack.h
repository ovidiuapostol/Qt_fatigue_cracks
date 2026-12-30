/***************************************************************************************
 * File: PFatigueCrack.h
 * Author: Ovidiu Apostol
 * Description:
 *    Abstract base class representing a generic fatigue crack used in crack propagation
 *    simulations. This class defines the common data structures, material and loading
 *    parameters, and mathematical interfaces required for computing crack growth
 *    according to PD 6493:1991 and related fracture mechanics formulations.
 *
 *    PFatigueCrack cannot be instantiated directly. Concrete crack types such as:
 *       - Semi‑elliptical surface cracks (PSurfaceCrack)
 *       - Embedded elliptical cracks (PEmbeddedCrack)
 *    must derive from this class and implement all pure virtual methods describing
 *    geometry‑dependent stress intensity factors and propagation conditions.
 *
 * Key Responsibilities:
 *    - Store crack geometry (a, c), material properties, loading conditions, and
 *      critical values.
 *    - Maintain current crack state per propagation cycle (PValuesPerCycle).
 *    - Provide thread‑safe cancellation via atomic stopRequested flag.
 *    - Provide UI callback mechanism for real‑time visualization of propagation.
 *    - Define virtual mathematical interfaces for stress intensity factor evaluation.
 *
 * Notes:
 *    - Copying is disabled because the class owns file resources (std::fstream).
 *    - Derived classes must implement all pure virtual functions related to crack
 *      geometry and stress intensity factor computation.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/

#ifndef PFATIGUECRACK_H
#define PFATIGUECRACK_H

#include "pmaterial.h"
#include "ploading.h"
#include "types.h"
#include <math.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include "types.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <functional>
#include <qstring.h>
#include <optional>

/****************************************************************************************
 * PFatigueCrack
 * Abstract base class for all fatigue crack types.
 * Provides common data structures, material/loading parameters, and mathematical
 * interfaces required for crack propagation simulations.
 ****************************************************************************************/
class PFatigueCrack
{
public:

    /************************************************************************************
     * PValuesPerCycle
     * Stores crack geometry and stress intensity factor values for a single propagation
     * cycle. Used for logging and UI updates.
     ************************************************************************************/
    class PValuesPerCycle
    {
    public:
        PValuesPerCycle();
        PValuesPerCycle(const PValuesPerCycle& values);
        virtual ~PValuesPerCycle() = default;

        // Save current cycle values to an open output file
        void Save(std::fstream& file) const;

        PValuesPerCycle& operator=(const PValuesPerCycle& values) = default;

        double ai;        // current minor axis [mm]
        double ci;        // current major axis [mm]
        double Kai;       // stress intensity factor in minor axis direction
        double Kci;       // stress intensity factor in major axis direction
        long int NrCycle; // current number of cycles

        std::optional<double> pi; //curent vbalue of the ligament. Used only for embedded crack
    };

    // Current crack state
    PValuesPerCycle current_value;

    // Simulation status
    EndReason endReason = EndReason::Unknown;
    SimulationState state = SimulationState::NotStarted;

    PFatigueCrack();          // default constructor
    virtual ~PFatigueCrack(); // virtual destructor

    // Disable copying (class owns file resources)
    PFatigueCrack(const PFatigueCrack&) = delete;
    PFatigueCrack& operator=(const PFatigueCrack&) = delete;

    // Thread‑safe cancellation flag
    std::atomic<bool> stopRequested {false};

    // UI callback for real‑time propagation updates
    std::function<void(const PValuesPerCycle&, const SimulationState&, EndReason&)> uiCallback;

    // Basic identification
    virtual QString crackName() const { return "Fatigue Crack"; }
    SimulationState isRunning() const { return state; }
    static QString endReasonToString(EndReason reason);

    /*******************************
    * Setters
    *******************************/
    void Set_axis_a(double value);
    void Set_axis_c(double value);
    void Set_material_C(double value);
    void Set_material_m(double value);
    void Set_material(const PMaterial& mat);

    void Set_loading(const PLoading& loading);
    void Set_loading_bending_min(double value);
    void Set_loading_bending_max(double value);
    void Set_loading_membrane_min(double value);
    void Set_loading_membrane_max(double value);

    void Set_critic_value_a(double value);
    void Set_critic_value_c(double value);
    void Set_critic_value_K(double value);
    void Set_critic_values(const PCritical& critic);

    /*******************************
    * Getters
    *******************************/
    double Get_axis_a() const;
    double Get_axis_c() const;
    double Get_material_C() const;
    double Get_material_m() const;
    const PMaterial& Get_material() const;

    const PLoading& Get_loading() const;
    double Get_loading_bending_max() const;
    double Get_loading_bending_min() const;
    double Get_loading_membrane_max() const;
    double Get_loading_membrane_min() const;

    double Get_critic_value_a() const;
    double Get_critic_value_c() const;
    double Get_critic_value_K() const;
    const PCritical& Get_critic_values() const;

    std::fstream& Get_output_file();
    std::string Get_output_file_name();

    double Get_ai() const;
    double Get_ci() const;
    double Get_Kai() const;
    double Get_Kci() const;
    double Get_Ni() const;

    /****************************************************************************************
    * Mathematical interface
    * All derived classes must implement these geometry‑dependent functions used for
    * stress intensity factor computation and propagation logic.
    ****************************************************************************************/

    virtual double fi(double a, double c); // complete elliptic integral (PD 6493:1991)
    virtual void initializeCurrentGeometry() = 0;
    virtual CrackPropCond TestConditii(double a, double c, double W, double B) = 0;
    virtual double M1(double a, double c) = 0;
    virtual double M2(double a, double c) = 0;
    virtual double M3(double a, double c) = 0;
    virtual double g(double a, double c, double B, const char direction) = 0;
    virtual double fteta(double a, double c, const char direction) = 0;
    virtual double fw(double a, double c, double W, double B) = 0;
    virtual double Mm(double a, double c, double W, double B, const char direction) = 0;
    virtual double H1(double a, double c, double B) = 0;
    virtual double G1(double a, double c) = 0;
    virtual double G2(double a, double c) = 0;
    virtual double H2(double a, double c, double B) = 0;
    virtual double H(double a, double c, double B, const char direction) = 0;
    virtual double Mb(double a, double c, double B, double W, const char direction) = 0;
    virtual double DeltaK(double a, double c, double B, double W, const char direction, CrackPropCond cond);
    virtual double DeltaKmax(double a, double c, double B, double W, const char direction, CrackPropCond cond);
    virtual double DeltaKTh();               // threshold ΔK
    virtual double Keff(double K);           // effective stress intensity factor

    virtual PropagationStepResult propagateStep() = 0;
 //   virtual void propagate() = 0;

protected:

    // Crack geometry [mm]
    double a; // small half‑axis
    double c; // large half‑axis

    // Material, loading, and critical values
    PMaterial material;
    PLoading loading;
    PCritical critical;

    // Output file name and stream
    std::string output_file_name;
    std::fstream output_file;
};
#endif // PFATIGUECRACK_H
