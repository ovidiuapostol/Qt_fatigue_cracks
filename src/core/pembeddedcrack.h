/***************************************************************************************
 * File: PEmbeddedCrack.h
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Declaration of the PEmbeddedCrack class, representing an embedded elliptical
 *    fatigue crack located entirely inside a plate.
 *
 *    The class derives from PFatigueCrack and implements the geometry-dependent
 *    calculations required for embedded crack propagation under cyclic loading.
 *
 *    The crack geometry is characterised by:
 *       - Plate thickness (B).
 *       - Plate width (W).
 *       - Elliptical crack dimensions (a, c), maintained by the base class.
 *       - Ligament, representing the remaining material between the crack
 *         boundary and the nearest plate surface.
 *
 * Key Responsibilities:
 *    - Store plate dimensions and the initial ligament.
 *    - Initialise the current embedded crack geometry.
 *    - Evaluate geometrical correction factors for stress-intensity calculations.
 *    - Check the applicability of membrane and bending loading conditions.
 *    - Execute individual fatigue crack propagation steps.
 *    - Detect propagation conditions requiring termination or transition.
 *
 *    When the embedded crack reaches the plate surface, propagateStep() reports
 *    the corresponding propagation result to PCrackSimulation.
 *
 *    The simulation controller is responsible for creating and activating the
 *    surface crack model and continuing propagation with the new geometry.
 *
 * Notes:
 *    - Common material, loading and propagation data are inherited from PFatigueCrack.
 *    - Geometry-dependent stress-intensity correction factors are implemented here.
 *    - Common stress-intensity calculations are provided by the base class.
 *    - PEmbeddedCrack does not own or manage the transitioned surface crack.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
#ifndef PEMBEDDEDCRACK_H
#define PEMBEDDEDCRACK_H

#include "pfatiguecrack.h"

/****************************************************************************************
 * PEmbeddedCrack
 *
 * Concrete fatigue crack model for an embedded elliptical crack in a plate.
 *
 * Implements the geometry-dependent calculations and propagation behaviour
 * required by the PFatigueCrack interface.
 ****************************************************************************************/
class PEmbeddedCrack : public PFatigueCrack
{
public:
    PEmbeddedCrack();
    PEmbeddedCrack(const PEmbeddedCrack& crack);            // copy constructor
    PEmbeddedCrack& operator=(const PEmbeddedCrack& crack); // assignment operator
    virtual ~PEmbeddedCrack();

    // Identification
    virtual QString crackName() const { return "Embedded Crack"; }

    /***********************************************
    * Access methods
    ***********************************************/
    void Set_plate_thicknes(double value);   // set plate thickness B
    void Set_plate_width(double value);      // set plate width W
    void Set_ligament(double value);         //set the "depth" of the embedded crack

    double Get_plate_thickness() const;      // get plate thickness B
    double Get_plate_width() const;          // get plate width W
    double Get_ligament() const;             //get the "depth" of the embedded crack

    /************************************************************************************
    * Loading conditions and effective geometry
    ************************************************************************************/

    // Checks the applicability of bending loading conditions.
    bool TestBendingConditions();
    // Checks the applicability of membrane loading conditions.
    bool TestMembraneConditions();
    // Calculates the effective plate thickness used in geometrical corrections.
    double Bprime();

    /************************************************************************************
    * Geometry initialization and propagation conditions
    ************************************************************************************/

    // Initializes the current crack dimensions and ligament.
    virtual void initializeCurrentGeometry();
    // Evaluates propagation conditions for the specified crack and plate dimensions.
    virtual CrackPropCond   TestConditii(double a, double c, double W, double B);

    /************************************************************************************
     * Geometry-dependent stress-intensity correction factors
     *
     * These functions implement the correction coefficients required for embedded
     * elliptical cracks under membrane and bending loading.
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
    // Executes one propagation step and reports its result to the controller.
    // May return SurfaceReached when the embedded crack reaches the plate surface.
    PropagationStepResult propagateStep() override;



private:
    double B;          // plate thickness [mm]
    double W;          // plate width [mm]
    double ligament;   //distance from the crack tip to the surface (embedded depth)
};

#endif // PEMBEDDEDCRACK_H
