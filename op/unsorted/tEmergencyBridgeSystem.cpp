// tEmergencyBridgeSystem: the ship's emergency bridge (a repairable ship system).
// Evidence:  RTTI (class tEmergencyBridgeSystem), vftable 0x00799a60; original file unknown.

#include "unsorted/tEmergencyBridgeSystem.h"

// FUNCTION: STARFLEETOP 0x00436cfc
// HYPOTHESIS: param_3 points at two ints (+4, +8) the system's levels are counted from.
tEmergencyBridgeSystem::tEmergencyBridgeSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_78 = 0;
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x52;
    field_1c = 0x14;
    vfunction94(6, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, so not called on the
    // constructed object's static type.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_18 = fn_00453c60("EmergencyBridge", 20000, 0);
    field_80 = false;
}
