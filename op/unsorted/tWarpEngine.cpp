#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tEngineGroupSystem.h"

// HYPOTHESIS: a global tMatrix at 0x0090b078; its name is not known.
// FUNCTION: STARFLEETOP 0x0043913d
// FUNCTION: STARFLEETOP 0x0043914e
tMatrix g_0090b078;

// FUNCTION: STARFLEETOP 0x00439160
tWarpEngine::tWarpEngine(fn_owner_type* param_1, tIndividualShipSystem* param_2, int* param_3, int param_4)
{
    field_28 = (int)param_2;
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
