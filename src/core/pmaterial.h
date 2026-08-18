/***************************************************************************************
* File: PMaterial.h
* Author: Ovidiu Apostol
*
* Description:
*    Declaration of the PMaterial class, which stores the material constants "C" and "m"
*    used in the Paris law for fatigue crack propagation:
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

#ifndef PMATERIAL_H
#define PMATERIAL_H

/***************************************************************************************
 * PMaterial
 * Stores the material constants "C" and "m" used in the Paris law for fatigue crack
 * propagation. Provides simple accessors and mutators.
 ***************************************************************************************/
class PMaterial
{
public:
    /***********************************************
    * Construction / Destruction
    ***********************************************/
    PMaterial();                     // default constructor
    PMaterial(const PMaterial& pm);  // copy constructor
    virtual ~PMaterial();            // destructor

    // Assignment operator
    PMaterial& operator=(const PMaterial& pm);

    /***********************************************
    * Access methods
    ***********************************************/
    double Get_M() const;            // Paris exponent m
    double Get_C() const;            // Paris coefficient C

    void Set_C(double value);        // set Paris coefficient C
    void Set_m(double value);        // set Paris exponent m

private:
    // Paris law exponent "m" (dimensionless)
    double m;

    // Paris law coefficient "C"
    // Units depend on calibration, e.g. [mm^(2.5) / (N·cycle)]
    double C;
};

#endif // PMATERIAL_H
