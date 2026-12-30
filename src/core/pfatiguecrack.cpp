/***************************************************************************************
 * File: PFatigueCrack.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the PFatigueCrack abstract base class, which provides the
 *    foundational data structures, material and loading parameters, and mathematical
 *    interfaces required for fatigue crack propagation simulations.
 *
 *    This class implements:
 *      - Construction/destruction and safe handling of output file resources.
 *      - Accessors and mutators for crack geometry, material properties, loading
 *        conditions, and critical values.
 *      - Storage and logging of per‑cycle crack propagation data (PValuesPerCycle).
 *      - Conversion of simulation end‑reason codes to human‑readable text.
 *      - A default implementation of the complete elliptic integral approximation
 *        used in PD 6493:1991.
 *
 *    PFatigueCrack serves as the common base for all crack types:
 *      - Semi‑elliptical surface cracks (PSurfaceCrack)
 *      - Embedded elliptical cracks (PEmbeddedCrack)
 *
 * Notes:
 *    - Copying is disabled because the class owns file resources (std::fstream).
 *    - Derived classes must implement all pure virtual methods related to geometry‑
 *      dependent stress intensity factor computation.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/

#include "pfatiguecrack.h"
#include "pmaterial.h"
#include "ploading.h"
#include <math.h>
#include <iostream>
#include <fstream>
#include <string.h>
//#include "types.h"

//////////////////////////////////////////////////////////////////////
// Construction / Destruction
//////////////////////////////////////////////////////////////////////

// Constructor: initialize output file name and open the output stream
PFatigueCrack::PFatigueCrack() : output_file_name("results.txt")
{
    output_file.open(output_file_name, std::ios::out);
}

// Destructor: ensure output file is closed
PFatigueCrack::~PFatigueCrack()
{
    output_file.close();
}

// Convert EndReason enum to human-readable text
QString PFatigueCrack::endReasonToString(EndReason reason)
{
    switch(reason)
    {
    case EndReason::UserCanceled:
        return "Canceled by user";

    case EndReason::AdmisibleDimmensionReached:
        return "Admissible Dimensions Reached";

    case EndReason::InstablePropagation:
        return "Unstable Propagation";

    case EndReason::InvalidConditions:
        return "Invalid Conditions";

    case EndReason::StressToSmall:
        return "Stress Too Small";

    case EndReason::FileError:
        return "Input File Error";

    default:
        return "Unknown End Reason";
    }
}

/****************************************/
/******** Access methods ****************/
/****************************************/

// Geometry setters
void PFatigueCrack::Set_axis_a(double value) { a = value; }
void PFatigueCrack::Set_axis_c(double value) { c = value; }

// Critical values setters
void PFatigueCrack::Set_critic_value_a(double value) { critical.a = value; }
void PFatigueCrack::Set_critic_value_c(double value) { critical.c = value; }
void PFatigueCrack::Set_critic_value_K(double value) { critical.K = value; }

void PFatigueCrack::Set_critic_values(const PCritical& critic)
{
    critical.a = critic.a;
    critical.c = critic.c;
    critical.K = critic.K;
}

// Material setters
void PFatigueCrack::Set_material_C(double value) { material.Set_C(value); }
void PFatigueCrack::Set_material_m(double value) { material.Set_m(value); }
void PFatigueCrack::Set_material(const PMaterial& mat) { material = mat; }

// Loading setters
void PFatigueCrack::Set_loading_bending_max(double value) { loading.Set_bending_max(value); }
void PFatigueCrack::Set_loading_bending_min(double value) { loading.Set_bending_min(value); }
void PFatigueCrack::Set_loading_membrane_max(double value) { loading.Set_membrane_max(value); }
void PFatigueCrack::Set_loading_membrane_min(double value) { loading.Set_membrane_min(value); }
void PFatigueCrack::Set_loading(const PLoading& load) { loading = load; }

// Critical values getters
double PFatigueCrack::Get_critic_value_a() const { return critical.a; }
double PFatigueCrack::Get_critic_value_c() const { return critical.c; }
double PFatigueCrack::Get_critic_value_K() const { return critical.K; }
const PCritical& PFatigueCrack::Get_critic_values() const { return critical; }

// Geometry getters
double PFatigueCrack::Get_axis_a() const { return a; }
double PFatigueCrack::Get_axis_c() const { return c; }

// Material getters
double PFatigueCrack::Get_material_C() const { return material.Get_C(); }
double PFatigueCrack::Get_material_m() const { return material.Get_M(); }
const PMaterial& PFatigueCrack::Get_material() const { return material; }

// Loading getters
double PFatigueCrack::Get_loading_bending_max() const { return loading.Get_bending_max(); }
double PFatigueCrack::Get_loading_bending_min() const { return loading.Get_bending_min(); }
double PFatigueCrack::Get_loading_membrane_max() const { return loading.Get_membrane_max(); }
double PFatigueCrack::Get_loading_membrane_min() const { return loading.Get_membrane_min(); }
const PLoading& PFatigueCrack::Get_loading() const { return loading; }

// PValuesPerCycle constructors
PFatigueCrack::PValuesPerCycle::PValuesPerCycle()
    : ai(0), ci(0), pi(std::nullopt),Kai(0), Kci(0), NrCycle(0)
{
}

PFatigueCrack::PValuesPerCycle::PValuesPerCycle(const PValuesPerCycle& values)
    : ai(values.ai), ci(values.ci), pi(values.pi), Kai(values.Kai), Kci(values.Kci), NrCycle(values.NrCycle)
{
}

// Current cycle getters
double PFatigueCrack::Get_ai() const { return current_value.ai; }
double PFatigueCrack::Get_ci() const { return current_value.ci; }
double PFatigueCrack::Get_Kai() const { return current_value.Kai; }
double PFatigueCrack::Get_Kci() const { return current_value.Kci; }
double PFatigueCrack::Get_Ni() const { return current_value.NrCycle; }

// Save current cycle values to file
void PFatigueCrack::PValuesPerCycle::Save(std::fstream& file) const
{
    file << NrCycle << " " << ai << " " << ci << "\n";
}

// Output file accessors
std::fstream& PFatigueCrack::Get_output_file() { return output_file; }
std::string PFatigueCrack::Get_output_file_name() { return output_file_name; }

double PFatigueCrack::DeltaK(double a, double c, double B, double W, const char direction, CrackPropCond cond)
{
    double delta_bending  = 0;
    double delta_membrane = 0;

    switch (cond)
    {
    case CrackPropCond::Bending:
        delta_bending  = loading.DeltaBendingStress();
        delta_membrane = 0;
        break;
    case CrackPropCond::Membrane:
        delta_bending = 0;
        delta_membrane = loading.DeltaMembraneStress();
        break;
    case CrackPropCond::BendingMembrane:
        delta_bending  = loading.DeltaBendingStress();
        delta_membrane = loading.DeltaMembraneStress();
        break;
    }

    double delta_K = delta_membrane * Mm(a, c, W, B, direction) +
                     delta_bending  * Mb(a, c, B, W, direction);

    return delta_K * sqrt(M_PI * a) / fi(a, c);
}

double PFatigueCrack::DeltaKmax(double a, double c, double B, double W, const char direction, CrackPropCond cond)
{

    double bending_max  = 0;
    double membrane_max = 0;

    switch (cond)
    {
    case CrackPropCond::Bending:
        bending_max  = loading.Get_bending_max();
        membrane_max = 0;
        break;
    case CrackPropCond::Membrane:
        bending_max = 0;
        membrane_max = loading.Get_membrane_max();
        break;
    case CrackPropCond::BendingMembrane:
        bending_max  = loading.Get_bending_max();
        membrane_max = loading.Get_membrane_max();
        break;
    }

    double delta_Kmax = membrane_max * Mm(a, c, W, B, direction) +
                        bending_max  * Mb(a, c, B, W, direction);

    return delta_Kmax * sqrt(M_PI * a) / fi(a, c);
}


//////////////////////////////////////////////////////////////////////
// Threshold ΔK and effective stress intensity factor
//////////////////////////////////////////////////////////////////////
double PFatigueCrack::DeltaKTh()
{
    double ro = loading.SkewCoefficient();

    if (ro > 0.5)
        return 63.0;
    if (ro >= 0.0)
        return 170.0 - 214.0 * ro;
    return 170.0;
}

double PFatigueCrack::Keff(double K)
{
    double ro        = loading.SkewCoefficient();
    double delta_Kth = DeltaKTh();

    if (K > (delta_Kth / ro))
        return K;
    else
        return (K - delta_Kth) / (1 - ro);
}

/***************************************************************************/
/******* Mathematical computations (geometry-dependent) ********************/
/***************************************************************************/

// Approximation of complete elliptic integral of the second kind (PD 6493:1991)
double PFatigueCrack::fi(double a, double c)
{
    double fi;

    if ((2.0 * a / c) <= 1.0)
        fi = sqrt(1.0 + 1.464 * pow((2.0 * a / c), 1.65));
    else
        fi = sqrt(1.0 + 1.464 * pow((c / a / 2.0), 1.65));

    return fi;
}
