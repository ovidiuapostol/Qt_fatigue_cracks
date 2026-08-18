/***************************************************************************************
 * File: PLoading.h
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Declaration of the PLoading class, which stores and manages the loading conditions
 *    applied to a plate containing a fatigue crack. The class provides accessors and
 *    simple computations for:
 *       - Membrane stress (minimum and maximum)
 *       - Bending stress  (minimum and maximum)
 *
 *    These loading parameters are used by crack propagation models to compute stress
 *    intensity factors, asymmetry coefficients, and ΔK values according to fracture
 *    mechanics formulations.
 *
 * Key Responsibilities:
 *    - Store membrane and bending stress ranges.
 *    - Provide basic derived quantities such as:
 *         * SkewCoefficient()        — asymmetry of the loading cycle
 *         * DeltaMembraneStress()    — Δσ_membrane
 *         * DeltaBendingStress()     — Δσ_bending
 *    - Support copying and assignment for convenience.
 *
 * Notes:
 *    - This class is intentionally lightweight and contains no dynamic resources.
 *    - Suitable for use inside higher‑level crack propagation classes.
 *
 * License:
 *    Private engineering tool — not intended for external distribution.
 ***************************************************************************************/

#ifndef PLOADING_H
#define PLOADING_H

/***************************************************************************************
* PLoading
* Stores membrane and bending stress values applied to a cracked plate. Provides
* accessors and simple derived computations used in crack propagation models.
***************************************************************************************/
class PLoading
{
public:
    /***********************************************
    * Construction / Destruction
    ***********************************************/
    PLoading();
    PLoading(const PLoading& loading);   // copy constructor
    virtual ~PLoading();

    PLoading& operator=(const PLoading& loading); // assignment operator

    /***********************************************
    * Access methods
    ***********************************************/
    void Set_bending_min(double value);
    void Set_bending_max(double value);
    void Set_membrane_min(double value);
    void Set_membrane_max(double value);

    double Get_bending_min() const;
    double Get_bending_max() const;
    double Get_membrane_min() const;
    double Get_membrane_max() const;

    /***********************************************
    * Derived computations
    ***********************************************/

    // Compute the asymmetry coefficient of the loading cycle
    double SkewCoefficient();

    // Difference between maximum and minimum membrane stress (Δσ_membrane)
    double DeltaMembraneStress();

    // Difference between maximum and minimum bending stress (Δσ_bending)
    double DeltaBendingStress();

private:
    // Bending stress range [MPa]
    double bending_min_stress;
    double bending_max_stress;

    // Membrane stress range [MPa]
    double membrane_min_stress;
    double membrane_max_stress;
};

#endif // PLOADING_H
