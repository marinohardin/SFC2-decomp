// Unit:      unsorted/tInternalRepairSystem.cpp
// Functions: 0x00438a95 to 0x00438a95, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tInternalRepairSystem.h"

// FUNCTION: STARFLEETOP 0x00438a95
// HYPOTHESIS: param_3 points at two ints (+4, +8) the system's levels are counted from, as in
// tBridgeSystem's constructor.
tInternalRepairSystem::tInternalRepairSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_78 = 0;
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x5f;
    field_1c = 0x14;
    vfunction94(6, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, so not called on the
    // constructed object's static type.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_18 = fn_00453c60("Internal Repair", 0, 0);
}
