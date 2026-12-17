#include "unsorted/tDamageControlGroupSystem.h"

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
