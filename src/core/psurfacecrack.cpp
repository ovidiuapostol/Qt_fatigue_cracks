/***************************************************************************************
 * File: PSurfaceCrack.cpp
 * Author: Ovidiu Apostol
 *
 * Description:
 *    Implementation of the PSurfaceCrack class, representing a semi‑elliptical surface
 *    crack in a finite‑thickness plate. This class derives from PFatigueCrack and
 *    implements all geometry‑dependent mathematical functions required for evaluating
 *    stress intensity factors, correction factors, and crack propagation according to
 *    PD 6493:1991 and related fracture mechanics formulations.
 *
 * Key Responsibilities:
 *    - Store plate geometry (thickness B and width W).
 *    - Implement validity checks for crack geometry and loading conditions.
 *    - Compute geometry‑specific stress intensity factor components:
 *         M1, M2, M3, g, fteta, fw, Mm, H1, H2, H, G1, G2, Mb.
 *    - Compute ΔK, ΔKmax, ΔK_th, and effective stress intensity factor Keff.
 *    - Execute the full propagation loop for semi‑elliptical surface cracks.
 *
 * Notes:
 *    - Surface cracks break the plate surface, unlike embedded cracks which remain
 *      internal. Many correction factors differ between these two geometries.
 *    - Plate dimensions B and W must be set before propagation.
 *    - The propagation loop writes cycle‑by‑cycle crack growth values to the output file.
 *
 * License:
 *    Private engineering tool — not intended for external distribution.
 ***************************************************************************************/

#include "psurfacecrack.h"

//////////////////////////////////////////////////////////////////////
// Construction / Destruction
//////////////////////////////////////////////////////////////////////

// Default constructor
PSurfaceCrack::PSurfaceCrack()
{
}

// Destructor
PSurfaceCrack::~PSurfaceCrack()
{
}

// Copy constructor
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

// Assignment operator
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

//////////////////////////////////////////////////////////////////////
// Plate geometry accessors
//////////////////////////////////////////////////////////////////////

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
void PSurfaceCrack::initializeCurrentGeometry()
{
    current_value.ai = Get_axis_a();
    current_value.ci = Get_axis_c();
    current_value.pi = std::nullopt;
}
//////////////////////////////////////////////////////////////////////
// Validity conditions for surface crack geometry
//////////////////////////////////////////////////////////////////////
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

CrackPropCond PSurfaceCrack::TestConditii(double a, double c, double W, double B)
{
    CrackPropCond result = CrackPropCond::NoConditions;

    if (TestSurfaceConditions(a,c, W,B))
    {
        result = CrackPropCond::BendingMembrane;
    }

    return result;
}

//////////////////////////////////////////////////////////////////////
// Stress intensity factor components (M1, M2, M3, g, fteta, fw, Mm)
//////////////////////////////////////////////////////////////////////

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

//////////////////////////////////////////////////////////////////////
// H1, H2, H, G1, G2 correction factors
//////////////////////////////////////////////////////////////////////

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


//////////////////////////////////////////////////////////////////////
// Crack propagation loop
//////////////////////////////////////////////////////////////////////

/****************************************************************************************
 * PSurfaceCrack::propagateStep()
 *
 * Performs one propagation step of 100 loading cycles for a
 * semi-elliptical surface crack.
 *
 * The function:
 *    - Checks geometrical validity conditions.
 *    - Calculates stress intensity factors.
 *    - Checks the propagation threshold.
 *    - Calculates crack growth using Paris' law.
 *    - Updates the current crack dimensions and cycle count.
 *    - Checks critical dimensions and stress intensity factors.
 *
 * Returns:
 *    Continue                  - Propagation may continue.
 *    InvalidConditions         - Geometry is outside validity limits.
 *    StressTooSmall            - Stress intensity range below threshold.
 *    CriticalDimensionsReached - Admissible dimensions reached.
 *    UnstablePropagation       - Critical stress intensity factor reached.
 *
 * File handling, cancellation and UI updates are managed separately.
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

void PSurfaceCrack::propagate()
{
    double delta_KTh = DeltaKTh();

    // Initialize current crack state
    current_value.ai      = Get_axis_a();
    current_value.ci      = Get_axis_c();
    current_value.pi      = std::nullopt;
    current_value.NrCycle = 0;

    state         = SimulationState::Running;
    stopRequested = false;

    // Check output file validity
    if (!output_file)
    {
        output_file.close();
        endReason = EndReason::FileError;
        return;
    }

    double Ka, Kc, KaMax, KcMax;

    do
    {
        if (stopRequested.load())
        {
            endReason = EndReason::UserCanceled;
            break;
        }

        // Check validity conditions
        if (CrackPropCond::NoConditions == TestConditii(current_value.ai, current_value.ci, W, B))
        {
            output_file.close();
            endReason = EndReason::InvalidConditions;
            break;
        }

        // Compute stress intensity factors
        Ka    = DeltaK(current_value.ai, current_value.ci, B, W, 'a',CrackPropCond::BendingMembrane);
        KaMax = DeltaKmax(current_value.ai, current_value.ci, B, W, 'a',CrackPropCond::BendingMembrane);

        Kc    = DeltaK(current_value.ai, current_value.ci, B, W, 'c',CrackPropCond::BendingMembrane);
        KcMax = DeltaKmax(current_value.ai, current_value.ci, B, W, 'c',CrackPropCond::BendingMembrane);

        // Check propagation threshold
        if ((delta_KTh > Ka) || (delta_KTh > Kc))
        {
            output_file.close();
            endReason = EndReason::StressToSmall;
            break;
        }

        // Effective stress intensity factors
        double Kaeff = Keff(Ka);
        double Kceff = Keff(Kc);

        // Crack growth increments
        double da = material.Get_C() * pow(Kaeff, material.Get_M());
        double dc = material.Get_C() * pow(Kceff, material.Get_M());

        // Update crack dimensions
        current_value.ai += (da * 100);
        current_value.ci += (dc * 100);
        current_value.NrCycle += 100;

        current_value.Kai = KaMax;
        current_value.Kci = KcMax;

        // Save cycle data
        current_value.Save(output_file);

        // UI callback
        if (uiCallback)
            uiCallback(current_value, state, endReason);

    }
    while (!(current_value.ai >= Get_critic_value_a() ||
             current_value.ci >= Get_critic_value_c() ||
             KcMax >= Get_critic_value_K() ||
             KaMax >= Get_critic_value_K()));

    output_file.close();
    state = SimulationState::Finished;

    // Determine final end reason
    if ((KcMax >= Get_critic_value_K()) || (KaMax >= Get_critic_value_K()))
        endReason = EndReason::InstablePropagation;

    if ((current_value.ai >= Get_critic_value_a()) ||
        (current_value.ci >= Get_critic_value_c()))
        endReason = EndReason::AdmisibleDimmensionReached;

    if (uiCallback)
        uiCallback(current_value, state, endReason);
}
