#include "unsorted/tDamageControlGroupSystem.h"
#include "unsorted/tIndividualShipSystemList.h"

// FUNCTION: STARFLEETOP 0x00438b2a
tDamageControlGroupSystem::tDamageControlGroupSystem(int param_1, int param_2, int* param_3, int param_4)
{
	field_28 = param_2;
	// HYPOTHESIS: param_1 is the owning ship.
	field_2c = (fn_owner_type*)param_1;
	field_0c = 0x5d;
	field_1c = 0x14;
	field_24 = new tIndividualShipSystemList;
	field_58 = 0;
	field_5c = 0;
	for (int i = 0; i < param_4; i++)
	{
		int* entry = &param_3[i * 5];
		tIndividualShipSystem* system;
		switch (entry[3])
		{
		case 0x5e:
			system = field_58 = new tDamageControlSystem(param_1, (int)this, entry, 1);
			break;
		case 0x5f:
			system = field_5c = new tInternalRepairSystem(param_1, (int)this, entry, 1);
			break;
		default:
			continue;
		}
		field_24->vfunction22(system);
	}
}

// MATCH-ONLY: the original's body is empty (vftable store, then the base destructor); both addresses verify exact.
// FUNCTION: STARFLEETOP 0x00438c3d
// MATCH-ONLY: empty body, as above.
// FUNCTION: STARFLEETOP 0x00438c59
tDamageControlGroupSystem::~tDamageControlGroupSystem()
{
}

// FUNCTION: STARFLEETOP 0x00438c64
int tDamageControlGroupSystem::fn_00438c64()
{
	switch (vfunction11())
	{
	case 0:
	case 1:
		return 0;
	case 2:
		return 1;
	case 3:
		return 2;
	case 4:
		return 3;
	case 5:
	case 6:
		return 4;
	case 7:
		return 5;
	case 8:
		return 6;
	case 9:
		return 7;
	case 10:
		return 8;
	case 11:
		return 9;
	default:
		return 10;
	}
}

// FUNCTION: STARFLEETOP 0x00438cd0
void tDamageControlGroupSystem::vfunction39(float param_1)
{
	if (field_58 != 0)
		field_58->vfunction39(param_1);
}
