//	tExcessDamageSystem.cpp: tExcessDamageSystem, the damage no other system takes.
// Evidence:  RTTI (original file unknown)

#include "unsorted/tExcessDamageSystem.h"

// FUNCTION: STARFLEETOP 0x00444cff
tExcessDamageSystem::tExcessDamageSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    field_0c = 0x60;
    field_1c = 0x14;
    field_78 = 0;
    vfunction94( 0, -1 );
    tIndividualShipSystem* system = this;
    system->vfunction49( param_3[2] - field_14 );
    system->vfunction47( param_3[1] - field_10 );
}
