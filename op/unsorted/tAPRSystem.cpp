#include "unsorted/tIndividualShipSystem.h"

// The constructor's class (RTTI); it adds no member past the base.
class tAPRSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: the argument types, as in tHullSystem; the fourth is not read.
	tAPRSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4);
};

// FUNCTION: STARFLEETOP 0x004392a4
tAPRSystem::tAPRSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4)
{
	field_28 = param_2;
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
