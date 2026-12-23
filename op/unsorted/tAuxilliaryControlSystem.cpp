// tAuxilliaryControlSystem: a ship's auxiliary control (a repairable ship system).
// Original file unknown; class layout reconstructed from the constructor only.

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the original has one more class level between tRepairableShipSystem and this
// one: its constructor, expanded here, does the work up to the slot 46 call, and this class's
// vftable is then stored again before the second slot 93 call.
class tAuxilliaryControlSystem : public tRepairableShipSystem
{
public:
    tAuxilliaryControlSystem(int param_1, int param_2, int* param_3, int param_4);

    bool field_80;
};

// FUNCTION: STARFLEETOP 0x00436dfe
// HYPOTHESIS: the arguments as tBridgeSystem's constructor takes them.
tAuxilliaryControlSystem::tAuxilliaryControlSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_78 = 0;
    field_28 = param_2;
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x61;
    field_1c = 0x14;
    vfunction94(6, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, as in tBridgeSystem's.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    vfunction94(6, -1);
    field_18 = fn_00453c60("AuxControl", 20000, 0);
    field_80 = false;
}
