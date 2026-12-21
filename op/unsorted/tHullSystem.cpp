#include "unsorted/tHullSystem.h"

// FUNCTION: STARFLEETOP 0x00439c49
tHullSystem::tHullSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4)
{
	field_28 = param_2;
	field_2c = param_1;
	// Both adjustments dispatch through the ship system's vftable.
	tIndividualShipSystem *system = this;
	system->vfunction49(param_3[2] - field_14);
	system->vfunction47(param_3[1] - field_10);
	field_0c = param_3[3];
	if (field_0c == 0x43 || field_0c == 0x44)
	{
		field_78 = 0;
		field_1c = 0x14;
		vfunction94(1, -1);
	}
	field_18 = fn_00453c60("Hull", 5000, 0);
}
