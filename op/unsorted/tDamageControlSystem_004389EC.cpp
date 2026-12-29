// tDamageControlSystem's constructor; original file unknown.

#include "unsorted/tDamageControlSystem.h"

// FUNCTION: STARFLEETOP 0x004389ec
// HYPOTHESIS: param_3 points at two ints (+4, +8) the system's levels are counted from, as in
// tBridgeSystem's constructor.
tDamageControlSystem::tDamageControlSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_80 = false;
    field_0c = 0x5e;
    field_1c = 0x14;
    field_78 = 0;
    vfunction94(3, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, so not called on the
    // constructed object's static type.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_18 = fn_00453c60("DamageControl", 0, 0);
    field_81 = false;
    field_84 = 0.0f;
}
