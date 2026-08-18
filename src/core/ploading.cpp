/***************************************************************************************
* File: PLoading.cpp
* Author: Ovidiu Apostol
*
* Description:
*    Implementation of the PLoading class, which stores and manages the membrane and
*    bending stress ranges applied to a plate containing a fatigue crack. These loading
*    parameters are used by crack propagation models to compute stress intensity factors,
*    asymmetry coefficients, and Δσ values according to fracture mechanics formulations.
*
* Key Responsibilities:
*    - Store minimum and maximum membrane stress.
*    - Store minimum and maximum bending stress.
*    - Provide simple derived quantities:
*         * SkewCoefficient()        — asymmetry of the loading cycle
*         * DeltaMembraneStress()    — Δσ_membrane
*         * DeltaBendingStress()     — Δσ_bending
*    - Support copying and assignment for convenience.
*
* Notes:
*    - This class is intentionally lightweight and contains no dynamic resources.
*    - Used as a component inside higher‑level crack propagation classes.
*
* License:
*    Private engineering tool — not intended for external distribution.
***************************************************************************************/

#include "ploading.h"

//////////////////////////////////////////////////////////////////////
// Construction / Destruction
//////////////////////////////////////////////////////////////////////

// Default constructor
PLoading::PLoading()
{
}

// Copy constructor
PLoading::PLoading(const PLoading& loading)
{
    bending_max_stress  = loading.Get_bending_max();
    bending_min_stress  = loading.Get_bending_min();
    membrane_max_stress = loading.Get_membrane_max();
    membrane_min_stress = loading.Get_membrane_min();
}

// Destructor
PLoading::~PLoading()
{
}

// Assignment operator
PLoading& PLoading::operator=(const PLoading& loading)
{
    bending_max_stress  = loading.Get_bending_max();
    bending_min_stress  = loading.Get_bending_min();
    membrane_max_stress = loading.Get_membrane_max();
    membrane_min_stress = loading.Get_membrane_min();
    return *this;
}

//////////////////////////////////////////////////////////////////////
// Access methods
//////////////////////////////////////////////////////////////////////

void PLoading::Set_bending_min(double value)    { bending_min_stress = value; }
void PLoading::Set_bending_max(double value)    { bending_max_stress = value; }
void PLoading::Set_membrane_min(double value)   { membrane_min_stress = value; }
void PLoading::Set_membrane_max(double value)   { membrane_max_stress = value; }

double PLoading::Get_bending_min() const        { return bending_min_stress; }
double PLoading::Get_bending_max() const        { return bending_max_stress; }
double PLoading::Get_membrane_min() const       { return membrane_min_stress; }
double PLoading::Get_membrane_max() const       { return membrane_max_stress; }

//////////////////////////////////////////////////////////////////////
// Derived computations
//////////////////////////////////////////////////////////////////////

// Compute the asymmetry coefficient of the loading cycle
double PLoading::SkewCoefficient()
{
    return (bending_min_stress + membrane_min_stress) /
           (bending_max_stress + membrane_max_stress);
}

// Difference between maximum and minimum membrane stress (Δσ_membrane)
double PLoading::DeltaMembraneStress()
{
    return membrane_max_stress - membrane_min_stress;
}

// Difference between maximum and minimum bending stress (Δσ_bending)
double PLoading::DeltaBendingStress()
{
    return bending_max_stress - bending_min_stress;
}
