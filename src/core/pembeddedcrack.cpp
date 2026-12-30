/***************************************************************************************
 * File: PEmbeddedCrack.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the embedded elliptical fatigue crack model.
 *
 *    PEmbeddedCrack represents an elliptical crack located entirely inside
 *    a plate and implements the geometry-dependent calculations required
 *    for fatigue crack propagation under cyclic loading.
 *
 *    The implementation includes:
 *       - Plate geometry and ligament management.
 *       - Initialization of the current crack geometry.
 *       - Verification of membrane and bending loading conditions.
 *       - Calculation of geometry-dependent stress-intensity correction factors.
 *       - Incremental crack propagation using Paris' law.
 *       - Detection of the embedded-to-surface transition.
 *
 *    Crack propagation is performed in increments of 100 loading cycles.
 *    Each step updates the crack dimensions, stress-intensity factors,
 *    accumulated cycle count and remaining ligament.
 *
 *    When the ligament reaches zero, propagateStep() reports SurfaceReached.
 *    PCrackSimulation is responsible for creating the corresponding surface
 *    crack and continuing the simulation with the new geometry.
 *
 * Notes:
 *    - Common material properties, loading parameters and stress-intensity
 *      calculations are inherited from PFatigueCrack.
 *    - Geometry-dependent correction factors are implemented in this class.
 *    - The complete propagation loop is managed by PCrackSimulation.
 *    - PEmbeddedCrack does not create or own the transitioned surface crack.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/
#include "pembeddedcrack.h"

/****************************************************************************************
 * PEmbeddedCrack::PEmbeddedCrack
 *
 * Default constructor.
 *
 * Initializes the inherited fatigue crack properties and sets the initial
 * ligament to zero.
 ****************************************************************************************/
PEmbeddedCrack::PEmbeddedCrack() : PFatigueCrack(), ligament(0.0)
{

}
PEmbeddedCrack::~PEmbeddedCrack()
{
}

/****************************************************************************************
 * PEmbeddedCrack::PEmbeddedCrack(const PEmbeddedCrack&)
 *
 * Creates a copy of an existing embedded crack.
 *
 * Copies:
 *    - Initial crack dimensions.
 *    - Material properties and loading conditions.
 *    - Critical crack dimensions and fracture parameters.
 *    - Current propagation state.
 *    - Plate geometry and ligament.
 *
 * The output file is reopened using the source crack's output filename.
 *
 * Note:
 *    The output stream itself is not copied.
 ****************************************************************************************/
PEmbeddedCrack::PEmbeddedCrack(const PEmbeddedCrack& crack)
{
    // Copy base crack geometry and parameters
    Set_axis_a(crack.Get_axis_a());
    Set_axis_c(crack.Get_axis_c());
    Set_material(crack.Get_material());
    Set_loading(crack.Get_loading());
    Set_critic_values(crack.Get_critic_values());

    // Copy current propagation state
    current_value = crack.current_value;

    // Copy output file name and reopen file
    std::string output_file_name = crack.output_file_name;
    output_file.open(output_file_name, std::ios::out);

    // Copy plate geometry
    B = crack.Get_plate_thickness();
    W = crack.Get_plate_width();
    ligament = crack.Get_ligament();
}

/****************************************************************************************
 * PEmbeddedCrack::operator=
 *
 * Assigns the properties of another embedded crack to this object.
 *
 * Copies the crack geometry, material properties, loading conditions,
 * critical values, current propagation state and plate dimensions.
 *
 * The existing output file is closed and reopened using the filename
 * associated with the source crack.
 *
 * Self-assignment is ignored.
 ****************************************************************************************/
PEmbeddedCrack& PEmbeddedCrack::operator=(const PEmbeddedCrack& crack)
{
    if (this != &crack)
    {
        Set_axis_a(crack.Get_axis_a());
        Set_axis_c(crack.Get_axis_c());
        Set_material(crack.Get_material());
        Set_loading(crack.Get_loading());
        Set_critic_values(crack.Get_critic_values());

        current_value = crack.current_value;

        // Reopen output file
        output_file_name = crack.output_file_name;
        output_file.close();
        output_file.open(output_file_name, std::ios::out);

        B = crack.Get_plate_thickness();
        W = crack.Get_plate_width();
        ligament = crack.Get_ligament();
    }
    return *this;
}

/****************************************************************************************
 * Plate geometry accessors
 *
 * Set and retrieve the plate thickness (B), plate width (W) and ligament.
 *
 * The ligament represents the remaining material between the embedded crack
 * boundary and the nearest plate surface.
 *
 * These values describe the configured geometry. The evolving ligament during
 * propagation is maintained separately in current_value.pi.
 ****************************************************************************************/

void PEmbeddedCrack::Set_plate_thicknes(double value)
{
    B = value;
}

void PEmbeddedCrack::Set_plate_width(double value)
{
    W = value;
}

void PEmbeddedCrack::Set_ligament(double value)
{
    ligament = value;
}

double PEmbeddedCrack::Get_plate_thickness() const
{
    return B;
}

double PEmbeddedCrack::Get_plate_width() const
{
    return W;
}

double PEmbeddedCrack::Get_ligament() const
{
    return ligament;
}

/****************************************************************************************
 * PEmbeddedCrack::Bprime
 *
 * Calculates the effective thickness used by the embedded crack correction factors.
 *
 * The effective thickness is defined as:
 *
 *    B' = a + 2 * ligament
 *
 * where:
 *    a        - Initial crack dimension.
 *    ligament - Configured ligament.
 ****************************************************************************************/
double PEmbeddedCrack::Bprime()
{
    return a + 2*ligament;
}

/****************************************************************************************
 * PEmbeddedCrack::initializeCurrentGeometry
 *
 * Initializes the current propagation geometry from the configured crack dimensions.
 *
 * Sets:
 *    - current_value.ai to the initial crack dimension a.
 *    - current_value.ci to the initial crack dimension c.
 *    - current_value.pi to the initial ligament.
 *
 * The accumulated cycle count is initialized by PCrackSimulation.
 ****************************************************************************************/
void PEmbeddedCrack::initializeCurrentGeometry()
{
    current_value.ai = Get_axis_a();
    current_value.ci = Get_axis_c();
    current_value.pi = Get_ligament();
}

/****************************************************************************************
 * PEmbeddedCrack::TestBendingConditions
 *
 * Checks whether the embedded crack geometry satisfies the applicability
 * conditions for bending loading.
 *
 * The condition is evaluated using the elliptical crack aspect ratio:
 *
 *    0 <= a / (2c) <= 0.5
 *
 * Returns true when the condition is satisfied.
 ****************************************************************************************/
// Check bending loading validity conditions
bool PEmbeddedCrack::TestBendingConditions()
{
    bool bending = false;
    // Geometrical ratios
    const double ratio_ac = a / (2.0 * c);
    bending = (ratio_ac >= 0.0) && (ratio_ac <= 0.5);
    return bending;
}
/****************************************************************************************
 * PEmbeddedCrack::TestMembraneConditions
 *
 * Checks whether the embedded crack geometry satisfies the applicability
 * conditions for membrane loading.
 *
 * The evaluation considers:
 *    - The elliptical crack aspect ratio a / (2c).
 *    - The crack dimension relative to plate width c / W.
 *    - The crack dimension relative to plate thickness a / (2B).
 *
 * The thickness-related limit depends on the crack aspect ratio.
 *
 * Returns true only when all applicable conditions are satisfied.
 ****************************************************************************************/
bool PEmbeddedCrack::TestMembraneConditions()
{
    bool membrane = false;
    // Geometrical ratios
    const double ratio_ac = a / (2.0 * c);
    const double ratio_cW = c / W;
    const double ratio_aB = a / (2.0 * B);

    // Condition 1: Elliptical crack aspect ratio
    const bool membrane1 = (ratio_ac >= 0.0) && (ratio_ac <= 1.0);

    // Condition 2: Crack length relative to plate width
    const bool membrane2 = (ratio_cW < 0.5);

    // Condition 3: Crack size relative to plate thickness
    bool membrane3 = false;

    if (ratio_ac >= 0.0 && ratio_ac <= 0.1)
    {
        membrane3 = ratio_aB < 0.625 * (a / c + 0.6);
    }
    else if (ratio_ac > 0.1 && ratio_ac <= 1.0)
    {
        membrane3 = ratio_aB < 0.5;
    }
    // Combined membrane validity
    membrane = membrane1 && membrane2 && membrane3;
    return membrane;
}

/****************************************************************************************
 * PEmbeddedCrack::TestConditii()
 *
 * Determines the applicable propagation conditions for an embedded elliptical crack.
 *
 * Evaluates the geometrical validity conditions for bending and membrane loading.
 *
 * Returns:
 *    Bending         - Only bending conditions are satisfied.
 *    Membrane        - Only membrane conditions are satisfied.
 *    BendingMembrane - Both conditions are satisfied.
 *    NoConditions    - Neither condition is satisfied.
 ****************************************************************************************/
CrackPropCond PEmbeddedCrack::TestConditii(double a, double c, double W, double B)
{
    const bool bending  = TestBendingConditions();
    const bool membrane = TestMembraneConditions();

    CrackPropCond conditions = CrackPropCond::NoConditions;

    if (bending && membrane)
    {
        conditions = CrackPropCond::BendingMembrane;
    }
    else if (bending)
    {
        conditions = CrackPropCond::Bending;
    }
    else if (membrane)
    {
        conditions = CrackPropCond::Membrane;
    }

    return conditions;
}

/****************************************************************************************
 * Geometry-dependent stress-intensity correction factors
 *
 * Implements the correction functions required for embedded elliptical cracks.
 *
 * The functions M1, M2, M3, g, fteta and fw describe different geometrical
 * contributions to the stress-intensity calculation.
 *
 * Mm combines these contributions into the membrane loading correction factor.
 *
 * The calculations depend on crack dimensions, plate geometry and, where
 * applicable, the evaluated direction along the crack front.
 ****************************************************************************************/

double PEmbeddedCrack::M1(double a, double c)
{
    if ((a /2/ c) <= 0.5)
        return 1;
    else
        return sqrt(c /a);
}

double PEmbeddedCrack::M2(double a, double c)
{
    return (0.05/(0.11+pow(a/c,1.5)));
}

double PEmbeddedCrack::M3(double a, double c)
{
    return (0.29/(0.23+pow(a/c,1.5)));
}

double PEmbeddedCrack::g(double a, double c, double B, const char direction)
{
    if(direction == 'c')
        return (1-((pow(a/Bprime(),4)*(2.6-sqrt(2*a/Bprime())))/(1+4*a/c)));
    else
        return 1;
}

double PEmbeddedCrack::fteta(double a, double c, const char direction)
{
    if(direction == 'c') //directia axei mici
    {
        if(a/2/c  <= 0.5)
            return sqrt(a/c);
        else
            return 1;
    }
    else          // directia axei mari
        return 1;
}

double PEmbeddedCrack::fw(double a, double c, double W, double B)
{
   return sqrt((1/cos(M_PI*c/2.0/W*sqrt(a/Bprime()))));
}
/****************************************************************************************
 * PEmbeddedCrack::Mm
 *
 * Calculates the geometry correction factor for membrane loading.
 *
 * Combines:
 *    - M1, M2 and M3 coefficients.
 *    - The effective thickness B'.
 *    - The geometrical correction g.
 *    - The crack-front correction fteta.
 *    - The finite-width correction fw.
 *
 * The result is used by the inherited stress-intensity calculations.
 ****************************************************************************************/
double PEmbeddedCrack::Mm(double a, double c, double W, double B, const char direction)
{
    double m1 = M1(a, c);
    double m2 = M2(a, c);
    double m3 = M3(a, c);
    double k  = g(a, c, B, direction);
    double ft = fteta(a, c, direction);
    double f  = fw(a, c, W, B);

    return (m1 + m2 * a * a / (Bprime() * Bprime()) + m3 * pow(a, 4) / pow(Bprime(), 4)) * k * ft * f;
}
/****************************************************************************************
 * PEmbeddedCrack::Mb
 *
 * Calculates the geometry correction factor for bending loading.
 *
 * Selects the coefficients A1, A2, A3 and A4 according to the ligament-to-thickness
 * ratio and the relative crack dimension.
 *
 * The resulting correction factor depends on the ligament, crack dimension
 * and plate thickness.
 ****************************************************************************************/
double PEmbeddedCrack::Mb(double a, double c, double B, double W, const char direction)
{
    double A1, A2, A3, A4;
    if((ligament/B) <= 0.1841)
    {
        A1 = 1.044;
        A2 = -2.44;
        A3 = 0;
        A4 = -3.166;
    };
    if((ligament/B > 0.1841) && (a/2.0/B <=0.125))
    {
        A1 = 0.94;
        A2 = -1.875;
        A3 = -0.1146;
        A4 = -1.844;
    };
    if((ligament/B >0.1841) && (a/2.0/B > 0.125))
    {
        A1 = 1.06;
        A2 = -2.20;
        A3 = -0.6666;
        A4 = -0.6666;
    };
    return (A1+A2*ligament/B+A3*a/2.0/B+A4*ligament*a/2.0/B/B);
}

/****************************************************************************************
 * Additional bending correction factors
 *
 * Implements the H1, H2, H, G1 and G2 functions used in the geometry-dependent
 * stress-intensity calculations.
 *
 * The correction factors depend on the elliptical crack aspect ratio and
 * the crack dimensions relative to the plate thickness.
 *
 * H selects the appropriate correction according to the evaluated direction
 * along the crack front.
 ****************************************************************************************/

double PEmbeddedCrack::H1(double a, double c, double B)
{
    double a_over_B = a / B;
    double c_over_a = c / a / 2.0;

    if ((a / c) <= 0.5)
        return 1.0 - 0.34 * a_over_B - 0.11 * (2.0 * a / c) * a_over_B;
    else
        return 1.0 - (0.04 + 0.41 * c_over_a) * a_over_B +
               (0.55 - 1.93 * pow(c_over_a, 0.75) + 1.38 * pow(c_over_a, 1.5)) *
                   a_over_B * a_over_B;
}

double PEmbeddedCrack::G1(double a, double c)
{
    if ((a / c) <= 0.5)
        return -1.22 - 0.12 * (2.0 * a / c);
    else
        return -2.11 + 0.77 * (c / a / 2.0);
}

double PEmbeddedCrack::G2(double a, double c)
{
    if ((a / c) <= 0.5)
        return 0.55 - 1.05 * pow((2.0 * a / c), 0.75) + 0.47 * pow((2.0 * a / c), 1.5);
    else
        return 0.55 - 0.72 * pow((c / a / 2.0), 0.75) + 0.14 * pow((c / a / 2.0), 1.5);
}

double PEmbeddedCrack::H2(double a, double c, double B)
{
    return 1.0 + G1(a, c) * a / B + G2(a, c) * a * a / (B * B);
}

double PEmbeddedCrack::H(double a, double c, double B, const char direction)
{
    if (direction == 'a')
        return H2(a, c, B);
    else
        return H1(a, c, B);
}


/****************************************************************************************
 * PEmbeddedCrack::propagateStep
 *
 * Performs one fatigue crack propagation increment of 100 loading cycles.
 *
 * Calculation sequence:
 *    1. Determine the applicable membrane and bending loading conditions.
 *    2. Calculate stress-intensity factor ranges for both crack directions.
 *    3. Calculate the maximum stress-intensity factors.
 *    4. Check whether the propagation threshold is exceeded.
 *    5. Calculate effective stress-intensity factors.
 *    6. Determine crack growth increments using Paris' law.
 *    7. Update crack dimensions, accumulated cycles and remaining ligament.
 *    8. Check transition and termination conditions.
 *
 * Possible results:
 *    Continue                  - Propagation may continue.
 *    InvalidConditions         - Geometry is outside the supported conditions.
 *    StressTooSmall            - Stress-intensity range is below the threshold.
 *    SurfaceReached            - The embedded crack has reached the plate surface.
 *    UnstablePropagation       - Critical fracture toughness has been reached.
 *    CriticalDimensionsReached - Admissible crack dimensions have been reached.
 *
 * Notes:
 *    - This method performs only one propagation increment.
 *    - The complete simulation loop is managed by PCrackSimulation.
 *    - SurfaceReached does not create a new crack object.
 *    - The geometry transition is performed by PCrackSimulation.
 ****************************************************************************************/
PropagationStepResult PEmbeddedCrack::propagateStep()
{
    {
        PropagationStepResult result = PropagationStepResult::Continue;

        // Determine applicable propagation conditions
        const CrackPropCond conditions = TestConditii(current_value.ai, current_value.ci, W, B);

        if (conditions == CrackPropCond::NoConditions)
        {
            result = PropagationStepResult::InvalidConditions;
        }
        else
        {
            const double a = current_value.ai;
            const double c = current_value.ci;

            // Calculate stress intensity factors
            const double Ka =
                DeltaK(a, c, B, W, 'a', conditions);

            const double Kc =
                DeltaK(a, c, B, W, 'c', conditions);

            const double KaMax =
                DeltaKmax(a, c, B, W, 'a', conditions);

            const double KcMax =
                DeltaKmax(a, c, B, W, 'c', conditions);

            // Check propagation threshold
            const double delta_KTh = DeltaKTh();

            if ((Ka < delta_KTh) || (Kc < delta_KTh))
            {
                result = PropagationStepResult::StressTooSmall;
            }
            else
            {
                // Calculate effective stress intensity factors
                const double Kaeff = Keff(Ka);
                const double Kceff = Keff(Kc);

                // Calculate crack growth increments using Paris' law
                const double da =
                    material.Get_C() * pow(Kaeff, material.Get_M());

                const double dc =
                    material.Get_C() * pow(Kceff, material.Get_M());

                // Update current crack geometry
                current_value.ai += da * 100.0;
                current_value.ci += dc * 100.0;
                current_value.NrCycle += 100;

                // Update remaining ligament
                if (current_value.pi)
                {
                    *current_value.pi -= da * 100.0;
                }

                // Store maximum stress intensity factors
                current_value.Kai = KaMax;
                current_value.Kci = KcMax;

                // Check whether the crack reached the surface
                if (current_value.pi &&
                    *current_value.pi <= 0.0)
                {
                    result = PropagationStepResult::SurfaceReached;
                }
                else if ((KaMax >= Get_critic_value_K()) ||
                         (KcMax >= Get_critic_value_K()))
                {
                    result = PropagationStepResult::UnstablePropagation;
                }
                else if ((current_value.ai >= Get_critic_value_a()) ||
                         (current_value.ci >= Get_critic_value_c()))
                {
                    result = PropagationStepResult::CriticalDimensionsReached;
                }
            }
        }

        return result;
    }
}
