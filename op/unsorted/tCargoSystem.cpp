// Unit:      unsorted/tCargoSystem.cpp
// Functions: 0x00439bb1 to 0x00439bb1, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the ship's cargo (vftable 0x0079ac0c), its constructor's parameters those of the
// other repairable systems.
class tCargoSystem : public tRepairableShipSystem
{
public:
    tCargoSystem(int param_1, int param_2, int* param_3, int param_4);
};

// FUNCTION: STARFLEETOP 0x00439bb1
// HYPOTHESIS: param_3 points at two ints (+4, +8) the system's levels are counted from, as in
// tBridgeSystem's constructor.
tCargoSystem::tCargoSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_78 = 0;
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x46;
    field_1c = 0x14;
    vfunction94(1, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, so not called on the
    // constructed object's static type.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_18 = fn_00453c60("Cargo", 5000, 0);
}
