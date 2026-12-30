#include "pembeddedcrack.h"

PEmbeddedCrack::PEmbeddedCrack() : PFatigueCrack(), ligament(0.0)
{

}
PEmbeddedCrack::~PEmbeddedCrack()
{
}

// Copy constructor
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

// Assignment operator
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

//////////////////////////////////////////////////////////////////////
// Plate geometry accessors
//////////////////////////////////////////////////////////////////////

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

double PEmbeddedCrack::Bprime()
{
    return a + 2*ligament;
}
void PEmbeddedCrack::initializeCurrentGeometry()
{
    current_value.ai = Get_axis_a();
    current_value.ci = Get_axis_c();
    current_value.pi = Get_ligament();
}

//////////////////////////////////////////////////////////////////////
// check the loading conditions for wich the propagation is computed for the embedded crack
//////////////////////////////////////////////////////////////////////
// Check bending loading validity conditions
bool PEmbeddedCrack::TestBendingConditions()
{
    bool bending = false;
    // Geometrical ratios
    const double ratio_ac = a / (2.0 * c);
    bending = (ratio_ac >= 0.0) && (ratio_ac <= 0.5);
    return bending;
}
// Check membrane loading validity conditions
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
#if 0
CrackPropCond PEmbeddedCrack::TestEmbeddedCrackPropConditions()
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
#endif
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

//////////////////////////////////////////////////////////////////////
// Stress intensity factor components (M1, M2, M3, g, fteta, fw, Mm)
//////////////////////////////////////////////////////////////////////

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
CrackPropCond PEmbeddedCrack::MembranePropagation()
{
#if 0
    Ka=deltatm*Mm_f_i(ci,ai,W,B,pi,'a')*sqrt(M_PI*ai)/fi(ai,ci);
    KaMax=tensmmax*Mm_f_i(ci,ai,W,B,pi,'a')*sqrt(M_PI*ai)/fi(ai,ci);
    Kc=deltatm*Mm_f_i(ci,ai,W,B,pi,'c')*sqrt(M_PI*ai)/fi(ai,ci);
    KcMax=tensmmax*Mm_f_i(ci,ai,W,B,pi,'c')*sqrt(M_PI*ai)/fi(ai,ci);
    if((deltakth > Ka) || (deltakth > Kc))
        return -1;  // solicitarile sunt prea mici

    if(Ka > deltakth/ro)
        Kaeff = Ka;
    else
        Kaeff = (Ka-deltakth)/(1-ro);
    if(Kc > deltakth/ro)
        Kceff = Kc;
    else
        Kceff = (Kc-deltakth)/(1-ro);



    //  Kaeff = Ka - deltakth;
    //  Kceff = Kc - deltakth;
    da = const_c*pow(Kaeff,const_m);
    dc = const_c*pow(Kceff,const_m);
    graf.abs = NrCicl;
    graf.ord = ai/grosplaca;
#endif
    return CrackPropCond::NoConditions;
}
CrackPropCond PEmbeddedCrack::BendingPropagation()
{

}
CrackPropCond PEmbeddedCrack::MembraneAndBendingPropagation()
{

}

//////////////////////////////////////////////////////////////////////
// H1, H2, H, G1, G2 correction factors
//////////////////////////////////////////////////////////////////////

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


//////////////////////////////////////////////////////////////////////
// Crack propagation loop
//////////////////////////////////////////////////////////////////////
/****************************************************************************************
 * PEmbeddedCrack::propagateStep()
 *
 * Performs one propagation increment of 100 loading cycles for an embedded
 * elliptical crack.
 *
 * The function evaluates the applicable loading conditions, calculates
 * stress intensity factors and crack growth increments, and updates the
 * current crack dimensions and remaining ligament.
 *
 * If the ligament reaches zero, the function reports SurfaceReached.
 * The transition itself is managed by PCrackSimulation.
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
void PEmbeddedCrack::propagate()
{
    double delta_KTh = DeltaKTh();
    CrackPropCond conditions;
    // Initialize current crack state
    current_value.ai      = Get_axis_a();
    current_value.ci      = Get_axis_c();
    current_value.pi      = Get_ligament();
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
        conditions = TestConditii(current_value.ai, current_value.ci, W, B);
        if (CrackPropCond::NoConditions == TestConditii(current_value.ai, current_value.ci, W, B))
        {
            output_file.close();
            endReason = EndReason::InvalidConditions;
            break;
        }

        // Compute stress intensity factors
        Ka    = DeltaK(current_value.ai, current_value.ci, B, W, 'a',conditions);
        KaMax = DeltaKmax(current_value.ai, current_value.ci, B, W, 'a',conditions);

        Kc    = DeltaK(current_value.ai, current_value.ci, B, W, 'c',conditions);
        KcMax = DeltaKmax(current_value.ai, current_value.ci, B, W, 'c',conditions);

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
