// tImpulseEngine's constructor; original file unknown.

#include "unsorted/tEngineGroupSystem.h"

// FUNCTION: STARFLEETOP 0x00439207
// HYPOTHESIS: param_3 points at two ints (+4, +8) the system's levels are counted from, as in
// tDamageControlSystem's constructor.
tImpulseEngine::tImpulseEngine(fn_owner_type* param_1, tIndividualShipSystem* param_2, int* param_3, int param_4)
{
    field_28 = (int)param_2;
    field_2c = param_1;
    field_0c = 0x4c;
    // HYPOTHESIS: dispatched through the vftable in the original, as in
    // tDamageControlSystem's constructor.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_1c = 0x32;
    field_78 = 1;
    vfunction94(5, -1);
    field_18 = fn_00453c60("ImpulsePower", 30000, 0);
}
