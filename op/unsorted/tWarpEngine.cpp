#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: no member or override past the base (the constructor's stores).
class tWarpEngine : public tRepairableShipSystem
{
public:
    // HYPOTHESIS: the argument types, as in tHullSystem; the fourth is not read.
    tWarpEngine(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
};

// FUNCTION: STARFLEETOP 0x00439160
tWarpEngine::tWarpEngine(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    // Both adjustments dispatch through the ship system's vftable.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_0c = param_3[3];
    if (field_0c == 0x49 || field_0c == 0x4a || field_0c == 0x4b)
    {
        field_1c = 0x32;
        field_78 = 2;
        vfunction94(10, -1);
    }
    field_18 = fn_00453c60("WarpPower", 40000, 0);
}
