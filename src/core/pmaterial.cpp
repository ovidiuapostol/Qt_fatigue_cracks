/***************************************************************************************
 * File: PMaterial.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the PMaterial class, which stores the material constants "C" and
 *    "m" used in the Paris law for fatigue crack propagation:
 *
 *        da/dN = C * (ΔK)^m
 *
 *    These parameters characterize the crack growth behavior of a material under cyclic
 *    loading and are required by all crack propagation models in the application.
 *
 * Key Responsibilities:
 *    - Store the Paris law coefficients C and m.
 *    - Provide simple accessors and mutators.
 *    - Support copying and assignment.
 *
 * Notes:
 *    - This class is intentionally lightweight and contains no dynamic resources.
 *    - Units:
 *         * m — dimensionless exponent
 *         * C — material constant (e.g., mm^(2.5) / (N·cycle)), depending on calibration
 *
 * License:
 *    Private engineering tool — not intended for external distribution.
 ***************************************************************************************/

#include "pmaterial.h"

//////////////////////////////////////////////////////////////////////
// Construction / Destruction
//////////////////////////////////////////////////////////////////////

// Default constructor
PMaterial::PMaterial()
{
}

// Copy constructor
PMaterial::PMaterial(const PMaterial& pm)
{
    C = pm.C;
    m = pm.m;
}

// Destructor
PMaterial::~PMaterial()
{
}

//////////////////////////////////////////////////////////////////////
// Assignment operator
//////////////////////////////////////////////////////////////////////

PMaterial& PMaterial::operator=(const PMaterial& pm)
{
    C = pm.C;
    m = pm.m;
    return *this;
}

//////////////////////////////////////////////////////////////////////
// Access methods
//////////////////////////////////////////////////////////////////////

void PMaterial::Set_m(double value)
{
    m = value;
}

void PMaterial::Set_C(double value)
{
    C = value;
}

double PMaterial::Get_C() const
{
    return C;
}

double PMaterial::Get_M() const
{
    return m;
}
