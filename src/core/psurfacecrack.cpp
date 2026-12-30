/***************************************************************************************
 * File: PSurfaceCrack.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the semi-elliptical surface fatigue crack model.
 *
 *    PSurfaceCrack represents a semi-elliptical crack intersecting the surface
 *    of a finite-thickness plate.
 *
 *    The class implements the geometry-dependent calculations required for
 *    stress-intensity evaluation and fatigue crack propagation under cyclic loading.
 *
 *    The mathematical formulation is based on PD 6493:1991 and related
 *    fracture-mechanics formulations.
 *
 *    The implementation includes:
 *       - Plate geometry management.
 *       - Initialization of the current surface crack geometry.
 *       - Verification of geometrical validity conditions.
 *       - Calculation of membrane and bending correction factors.
 *       - Incremental crack propagation using Paris' law.
 *       - Detection of propagation termination conditions.
 *
 *    Each propagation step represents an increment of 100 loading cycles.
 *    The crack dimensions and accumulated cycle count are updated accordingly.
 *
 *    The surface crack model can be used either as the initial crack geometry
 *    or as the continuation geometry following an embedded-to-surface transition.
 *
 * Notes:
 *    - Common material properties, loading parameters and stress-intensity
 *      calculations are inherited from PFatigueCrack.
 *    - Geometry-dependent correction factors are implemented in this class.
 *    - The complete propagation loop is managed by PCrackSimulation.
 *    - Output file handling, cancellation and UI updates are managed by
 *      the simulation controller.
 *    - Plate dimensions B and W must be initialized before propagation.
 *
 * License:
 *    Private — not intended for external distribution.
 ***************************************************************************************/

#include "psurfacecrack.h"

/****************************************************************************************
 * Construction and destruction
 *
 * Provides default construction, copying, assignment and destruction of
 * semi-elliptical surface crack objects.
 ****************************************************************************************/

// Default constructor
PSurfaceCrack::PSurfaceCrack()
{
}

// Destructor
PSurfaceCrack::~PSurfaceCrack()
{
}

/****************************************************************************************
 * PSurfaceCrack::PSurfaceCrack(const PSurfaceCrack&)
 *
 * Copy constructor.
 *
 * Copies crack geometry, material properties, loading conditions, critical values,
 * current propagation state and plate dimensions.
 *
 * Reopens the output file using the source crack's output filename.
 * The output stream itself is not copied.
 ****************************************************************************************/
PSurfaceCrack::PSurfaceCrack(const PSurfaceCrack& crack)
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
}

/****************************************************************************************
 * PSurfaceCrack::operator=
 *
 * Assignment operator.
 *
 * Copies crack geometry, material properties, loading conditions, critical values,
 * current propagation state and plate dimensions.
 *
 * Closes the existing output file and reopens it using the source crack's
 * output filename.
 *
 * Self-assignment is ignored.
 ****************************************************************************************/
PSurfaceCrack& PSurfaceCrack::operator=(const PSurfaceCrack& crack)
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
    }
    return *this;
}

/****************************************************************************************
 * Plate geometry accessors
 *
 * Set and retrieve the plate thickness (B) and plate width (W).
 *
 * These dimensions are used in geometry validity checks and stress-intensity
 * correction factors.
 ****************************************************************************************/

void PSurfaceCrack::Set_plate_thicknes(double value)
{
    B = value;
}

void PSurfaceCrack::Set_plate_width(double value)
{
    W = value;
}

double PSurfaceCrack::Get_plate_thickness() const
{
    return B;
}

double PSurfaceCrack::Get_plate_width() const
{
    return W;
}
/****************************************************************************************
 * PSurfaceCrack::initializeCurrentGeometry
 *
 * Initializes the current propagation geometry using the configured crack dimensions.
 *
 * Sets:
 *    - current_value.ai to the initial crack depth a.
 *    - current_value.ci to the initial crack dimension c.
 *    - current_value.pi to std::nullopt, since ligament is not applicable
 *      to a surface crack.
 *
 * The accumulated loading cycle count is initialized by PCrackSimulation.
 ****************************************************************************************/
void PSurfaceCrack::initializeCurrentGeometry()
{
    current_value.ai = Get_axis_a();
    current_value.ci = Get_axis_c();
    current_value.pi = std::nullopt;
}
/****************************************************************************************
 * PSurfaceCrack::TestSurfaceConditions
 *
 * Checks whether the surface crack geometry satisfies the applicability limits
 * of the implemented stress-intensity correction formulas.
 *
 * The evaluation considers:
 *    - Crack depth relative to crack length (a/c).
 *    - Crack depth relative to plate thickness (a/B).
 *    - Crack length relative to plate width (c/W).
 *
 * The permissible a/B ratio depends on the crack aspect ratio.
 *
 * Returns true when the geometry satisfies all implemented conditions.
 ****************************************************************************************/
bool PSurfaceCrack::TestSurfaceConditions(double a, double c, double W, double B)
{
    double a_over_c_ratio = a / c;
    double a_over_B_ratio = a / B;

    double first_comparison_coeficient  = 1.25 * (2 * a_over_c_ratio + 0.6);
    double second_comparison_coeficient = 0.5;

    // Crack too large relative to plate width
    if ((c / W) >= 0.5)
        return false;

    // Invalid a/c ratio       &&
    if ((a_over_c_ratio < 0.0) || (a_over_c_ratio > 1.0))
        return false;

    // Region 1: small a/c ratio
    if ((a_over_c_ratio >= 0.0) && (a_over_c_ratio <= 0.1))
        return (a_over_B_ratio < first_comparison_coeficient);

    // Region 2: general case
    return (a_over_B_ratio < second_comparison_coeficient);
}
/****************************************************************************************
 * PSurfaceCrack::TestConditii
 *
 * Determines the applicable propagation conditions for a surface crack.
 *
 * Returns:
 *    BendingMembrane - The geometry satisfies the implemented validity conditions.
 *    NoConditions    - The geometry is outside the supported validity limits.
 *
 * Both membrane and bending correction factors are available for valid geometries.
 ****************************************************************************************/
CrackPropCond PSurfaceCrack::TestConditii(double a, double c, double W, double B)
{
    CrackPropCond result = CrackPropCond::NoConditions;

    if (TestSurfaceConditions(a,c, W,B))
    {
        result = CrackPropCond::BendingMembrane;
    }

    return result;
}

/****************************************************************************************
 * Geometry-dependent membrane correction factors
 *
 * Implements the correction functions M1, M2, M3, g, fteta and fw for
 * semi-elliptical surface cracks.
 *
 * These functions account for the crack aspect ratio, relative crack depth,
 * finite plate width and evaluated position along the crack front.
 *
 * Mm combines these contributions into the membrane loading correction factor
 * used by the inherited stress-intensity calculations.
 ****************************************************************************************/

double PSurfaceCrack::M1(double a, double c)
{
    if ((a / c) <= 0.5)
        return 1.13 - 0.18 * a / c;
    else
        return sqrt(c / a / 2.0) * (1 + 0.04 * c / a / 2.0);
}

double PSurfaceCrack::M2(double a, double c)
{
    if ((a / c) <= 0.5)
        return 0.89 / (0.2 + 2.0 * a / c) - 0.54;
    else
        return 0.2 * pow(c, 4) / (pow(a, 4) * 16);
}

double PSurfaceCrack::M3(double a, double c)
{
    if ((a / c) <= 0.5)
        return 0.5 - 1.0 / (0.65 + 2.0 * a / c) + 14.0 * pow((1.0 - 2.0 * a / c), 24.0);
    else
        return -0.11 * pow(c, 4) / (pow(a, 4) * 16.0);
}

double PSurfaceCrack::g(double a, double c, double B, const char direction)
{
    if ((a / c) <= 0.5)
    {
        if (direction == 'c')
            return 1.1 + 0.35 * a * a / (B * B);
        else
            return 1.0;
    }
    else
    {
        if (direction == 'c')
            return 1.1 + 0.35 * (c / a / 2.0) * a * a / (B * B);
        else
            return 1.0;
    }
}

double PSurfaceCrack::fteta(double a, double c, const char direction)
{
    if (direction == 'a')
        return 1.0;

    if ((a / (2.0 * c)) <= 0.5)
        return sqrt(2.0 * a / c);
    else
        return 1.0;
}

double PSurfaceCrack::fw(double a, double c, double W, double B)
{
    return sqrt(1.0 / cos((M_PI * c / W / 2.0) * sqrt(a / B)));
}
/****************************************************************************************
 * PSurfaceCrack::Mm
 *
 * Calculates the geometry correction factor for membrane loading.
 *
 * Combines:
 *    - M1, M2 and M3 coefficients.
 *    - Relative crack depth a/B.
 *    - Geometrical correction g.
 *    - Crack-front correction fteta.
 *    - Finite-width correction fw.
 *
 * The result is used by the inherited stress-intensity calculations.
 ****************************************************************************************/
double PSurfaceCrack::Mm(double a, double c, double W, double B, const char direction)
{
    double m1 = M1(a, c);
    double m2 = M2(a, c);
    double m3 = M3(a, c);
    double k  = g(a, c, B, direction);
    double ft = fteta(a, c, direction);
    double f  = fw(a, c, W, B);

    return (m1 + m2 * a * a / (B * B) + m3 * pow(a, 4) / pow(B, 4)) * k * ft * f;
}

/****************************************************************************************
 * Geometry-dependent bending correction factors
 *
 * Implements H1, H2, G1 and G2 for semi-elliptical surface cracks.
 *
 * These functions depend on the crack aspect ratio and relative crack depth.
 *
 * H selects the appropriate correction according to the evaluated direction
 * along the crack front.
 ****************************************************************************************/

double PSurfaceCrack::H1(double a, double c, double B)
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

double PSurfaceCrack::G1(double a, double c)
{
    if ((a / c) <= 0.5)
        return -1.22 - 0.12 * (2.0 * a / c);
    else
        return -2.11 + 0.77 * (c / a / 2.0);
}

double PSurfaceCrack::G2(double a, double c)
{
    if ((a / c) <= 0.5)
        return 0.55 - 1.05 * pow((2.0 * a / c), 0.75) + 0.47 * pow((2.0 * a / c), 1.5);
    else
        return 0.55 - 0.72 * pow((c / a / 2.0), 0.75) + 0.14 * pow((c / a / 2.0), 1.5);
}

double PSurfaceCrack::H2(double a, double c, double B)
{
    return 1.0 + G1(a, c) * a / B + G2(a, c) * a * a / (B * B);
}

double PSurfaceCrack::H(double a, double c, double B, const char direction)
{
    if (direction == 'a')
        return H2(a, c, B);
    else
        return H1(a, c, B);
}

double PSurfaceCrack::Mb(double a, double c, double B, double W, const char direction)
{
    return Mm(a, c, W, B, direction) * H(a, c, B, direction);
}


/****************************************************************************************
 * PSurfaceCrack::propagateStep
 *
 * Performs one fatigue crack propagation increment of 100 loading cycles.
 *
 * Calculation sequence:
 *    1. Check the applicability of the surface crack geometry.
 *    2. Calculate stress-intensity factor ranges for both crack directions.
 *    3. Calculate the maximum stress-intensity factors.
 *    4. Check whether the propagation threshold is exceeded.
 *    5. Calculate effective stress-intensity factors.
 *    6. Determine crack growth increments using Paris' law.
 *    7. Update crack dimensions and accumulated loading cycles.
 *    8. Check termination conditions.
 *
 * Possible results:
 *    Continue                  - Propagation may continue.
 *    InvalidConditions         - Geometry is outside the supported validity limits.
 *    StressTooSmall            - Stress-intensity range is below the threshold.
 *    CriticalDimensionsReached - Admissible crack dimensions have been reached.
 *    UnstablePropagation       - Critical fracture toughness has been reached.
 *
 * Notes:
 *    - This method performs only one propagation increment.
 *    - The complete simulation loop is managed by PCrackSimulation.
 *    - Output file handling, cancellation and UI notifications are managed
 *      by the simulation controller.
 ****************************************************************************************/
PropagationStepResult PSurfaceCrack::propagateStep()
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

            // Update crack geometry after 100 cycles
            current_value.ai += da * 100.0;
            current_value.ci += dc * 100.0;
            current_value.NrCycle += 100;

            // Store maximum stress intensity factors
            current_value.Kai = KaMax;
            current_value.Kci = KcMax;

            // Check termination conditions
            if ((KaMax >= Get_critic_value_K()) ||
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

