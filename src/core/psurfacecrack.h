/***************************************************************************************
 * File: PSurfaceCrack.h
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Declaration of the PSurfaceCrack class, representing a semi-elliptical surface
 *    fatigue crack in a finite-thickness plate.
 *
 *    The class derives from PFatigueCrack and implements the geometry-dependent
 *    calculations required for stress-intensity evaluation and fatigue crack
 *    propagation under cyclic loading.
 *
 *    The mathematical formulation is based on PD 6493:1991 and related
 *    fracture-mechanics formulations.
 *
 *    The surface crack model can be used:
 *       - As the initial crack geometry configured by the user.
 *       - As the continuation geometry when an embedded elliptical crack
 *         reaches the plate surface.
 *
 * Key Responsibilities:
 *    - Store plate geometry (thickness B and width W).
 *    - Initialize the current surface crack geometry.
 *    - Evaluate geometrical validity and loading conditions.
 *    - Implement geometry-dependent stress-intensity correction factors:
 *         * M1, M2, M3
 *         * g, fteta, fw, Mm
 *         * H1, H2, H, G1, G2
 *         * Mb
 *    - Execute individual fatigue crack propagation steps.
 *    - Report propagation and termination conditions to PCrackSimulation.
 *
 * Notes:
 *    - Common material, loading and propagation data are inherited from PFatigueCrack.
 *    - Common stress-intensity calculations (DeltaK, DeltaKmax, DeltaKTh and Keff)
 *      are implemented in the base class.
 *    - Geometry-dependent correction factors are implemented in PSurfaceCrack.
 *    - The complete propagation loop is managed by PCrackSimulation.
 *    - Plate dimensions B and W must be initialized before propagation.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/

#ifndef PSURFACECRACK_H
#define PSURFACECRACK_H

#include "pfatiguecrack.h"

/****************************************************************************************
 * PSurfaceCrack
 *
 * Concrete fatigue crack model for a semi-elliptical surface crack in a plate.
 *
 * Implements geometry-dependent stress-intensity correction factors and individual
 * propagation steps through the PFatigueCrack interface.
 ****************************************************************************************/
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
    virtual CrackPropCond   TestConditii(double a, double c, double W, double B);
    virtual bool TestSurfaceConditions(double a, double c, double W, double B);
    virtual void initializeCurrentGeometry();
    /************************************************************************************
     * Geometry-dependent stress-intensity correction factors
     *
     * These functions implement the correction coefficients required for
     * semi-elliptical surface cracks under membrane and bending loading.
     *
     * The direction parameter identifies the evaluated position on the crack front.
     ************************************************************************************/
    virtual double M1(double a, double c);
    virtual double M2(double a, double c);
    virtual double M3(double a, double c);
    virtual double g(double a, double c, double B, const char direction);
    virtual double fteta(double a, double c, const char direction);
    virtual double fw(double a, double c, double W, double B);
    // Membrane loading correction factor.
    virtual double Mm(double a, double c, double W, double B, const char direction);
    virtual double H1(double a, double c, double B);
    virtual double G1(double a, double c);
    virtual double G2(double a, double c);
    virtual double H2(double a, double c, double B);
    virtual double H(double a, double c, double B, const char direction);
    // Bending loading correction factor.
    virtual double Mb(double a, double c, double B, double W, const char direction);

    /***********************************************
    * Crack propagation
    ***********************************************/
    // Executes one propagation step and returns the corresponding result.
    // The complete simulation loop is controlled by PCrackSimulation.
    PropagationStepResult propagateStep() override;

private:
    double B;   // plate thickness [mm]
    double W;   // plate width [mm]
};

#endif // PSURFACECRACK_H
