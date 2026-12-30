#ifndef PEMBEDDEDCRACK_H
#define PEMBEDDEDCRACK_H

#include "pfatiguecrack.h"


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

    /***********************************************
    * Stress intensity factor components
    * Geometry‑dependent functions
    ***********************************************/
    bool TestBendingConditions();
    bool TestMembraneConditions();
    double Bprime();    //effective thickness;
    CrackPropCond MembranePropagation();
    CrackPropCond BendingPropagation();
    CrackPropCond MembraneAndBendingPropagation();
    virtual void initializeCurrentGeometry();
    virtual CrackPropCond   TestConditii(double a, double c, double W, double B);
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
    * Stress intensity factor calculations inherited from base class
    ***********************************************/

    /***********************************************
    * Crack propagation
    ***********************************************/
    PropagationStepResult propagateStep() override;
    virtual void propagate() override;

private:
    double B;          // plate thickness [mm]
    double W;          // plate width [mm]
    double ligament;   //distance from the crack tip to the surface (embedded depth)
};

#endif // PEMBEDDEDCRACK_H
