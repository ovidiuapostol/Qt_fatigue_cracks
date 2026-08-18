/********************************************************/
/*		File: types.h                                   */
/* Contains typedefs and exception classes              */
/********************************************************/

#ifndef TYPES_H
#define TYPES_H
/*************************************************/
/*       structure with critical values          */
/*  for a crack                                  */
/*************************************************/

typedef struct
{
    double a;	//critical value of "a" (no computation is done after "a"
                //reaches this value)
    double c;	//critical value of "c"
    double K;	//critical value for stress intensity factor (if K reache this
                //value, the crack propagation is not stable)
}PCritical;

enum class EndReason {
    UserCanceled,                      //user has pressed the "Cancel" button
    AdmisibleDimmensionReached,        //crack dimensions grew untill admissible values was reached
    InstablePropagation,               //KI (stress intensity factor) has reached critical value. When
                                       //this value is reached, the crack does not grow anymore via fatigue cycles
                                       //but just "suddenly" grow and produce fracture
    InvalidConditions,                 //the algorithm is naot valid for the current geometrical configuration
    StressToSmall,                     //crack does not propagate under this stresses
    FileError,                         //the results file can not be open
    Unknown
};

enum class SimulationState {
    NotStarted,                         //simulation was not started yet (propagate function was not yet called)
    Running,                            //propagate function is running"
    Finished                            //one of the EndReasons from above (except Unknown) was reached/set, and the propagation loop
                                        //was left/finished
};

#endif // TYPES_H
