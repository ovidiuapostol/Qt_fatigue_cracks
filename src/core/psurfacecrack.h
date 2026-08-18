/***************************************************************************************
* File: PSurfaceCrack.h
* Author: Ovidiu Apostol
*
* Description:
*    Declaration of the PSurfaceCrack class, representing a semi‑elliptical surface
*    crack in a finite‑thickness plate. This class derives from PFatigueCrack and
*    implements all geometry‑dependent mathematical functions required for evaluating
*    stress intensity factors and crack propagation according to PD 6493:1991 and
*    related fracture mechanics formulations.
*
* Key Responsibilities:
*    - Store plate geometry (thickness B and width W).
*    - Implement validity checks for crack geometry and loading conditions.
*    - Provide geometry‑specific stress intensity factor components:
*         * M1, M2, M3
*         * g, fteta, fw, Mm
*         * H1, H2, H, G1, G2
*         * Mb
*    - Compute ΔK, ΔKmax, ΔK_th, and effective stress intensity factor Keff.
*    - Implement the full propagation loop for semi‑elliptical surface cracks.
*
* Notes:
*    - This class models cracks breaking the surface of the plate (surface flaws),
*      unlike embedded elliptical cracks which remain fully internal.
*    - Plate dimensions B and W must be set before propagation.
*
* License:
*    Private engineering tool — not intended for external distribution.
***************************************************************************************/

#ifndef PSURFACECRACK_H
#define PSURFACECRACK_H

#include "pfatiguecrack.h"

/***************************************************************************************
* PSurfaceCrack
* Represents a semi‑elliptical surface crack in a finite‑thickness plate. Implements
* geometry‑dependent stress intensity factor calculations and propagation logic.
***************************************************************************************/
class PSurfaceCrack : public PFatigueCrack
{
public:
    PSurfaceCrack();                                      // default constructor
    PSurfaceCrack(const PSurfaceCrack& crack);            // copy constructor
    PSurfaceCrack& operator=(const PSurfaceCrack& crack); // assignment operator
    virtual ~PSurfaceCrack();

    // Identification
    virtual QString crackName() const { return "Surface Crack"; }

    /***********************************************
    * Access methods
    ***********************************************/
    void Set_plate_thicknes(double value);   // set plate thickness B
    void Set_plate_width(double value);      // set plate width W

    double Get_plate_thickness() const;      // get plate thickness B
    double Get_plate_width() const;          // get plate width W

    /***********************************************
    * Stress intensity factor components
    * Geometry‑dependent functions
    ***********************************************/
    virtual bool   TestConditii(double a, double c, double W, double B);
    virtual double M1(double a, double c);
    virtual double M2(double a, double c);
    virtual double M3(double a, double c);
    virtual double g(double a, double c, double B, const char direction);
    virtual double fteta(double a, double c, const char direction);
    virtual double fw(double a, double c, double W, double B);
    virtual double Mm(double a, double c, double W, double B, const char direction);
    virtual double H1(double a, double c, double B);
    virtual double G1(double a, double c);
    virtual double G2(double a, double c);
    virtual double H2(double a, double c, double B);
    virtual double H(double a, double c, double B, const char direction);
    virtual double Mb(double a, double c, double B, double W, const char direction);

    /***********************************************
    * Stress intensity factor calculations
    ***********************************************/
    virtual double DeltaK(double a, double c, double B, double W, const char direction);
    virtual double DeltaKmax(double a, double c, double B, double W, const char direction);
    virtual double DeltaKTh();               // threshold ΔK
    virtual double Keff(double K);           // effective stress intensity factor

    /***********************************************
    * Crack propagation
    ***********************************************/
    virtual void propagate();

private:
    double B;   // plate thickness [mm]
    double W;   // plate width [mm]
};

#endif // PSURFACECRACK_H
