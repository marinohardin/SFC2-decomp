// tBarracksSystem: the ship's barracks (a repairable ship system).
// Original file unknown.

#include "unsorted/tBarracksSystem.h"

// FUNCTION: STARFLEETOP 0x0044957a
tBarracksSystem::tBarracksSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_78 = 0;
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x47;
    field_1c = 0x14;
    vfunction94(1, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, so not called on the
    // constructed object's static type.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
}
