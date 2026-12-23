#include "unsorted/tEngineGroupSystem.h"

// FUNCTION: STARFLEETOP 0x004392a4
tAPRSystem::tAPRSystem(fn_owner_type* param_1, tIndividualShipSystem* param_2, int* param_3, int param_4)
{
	field_28 = (int)param_2;
	field_2c = param_1;
	field_0c = 0x4d;
	field_1c = 0x32;
	field_78 = 1;
	vfunction94(4, -1);
	// Both adjustments dispatch through the ship system's vftable.
	tIndividualShipSystem *system = this;
	system->vfunction49(param_3[2] - field_14);
	system->vfunction47(param_3[1] - field_10);
	field_18 = fn_00453c60("AuxPowerReserve", 20000, 0);
}
