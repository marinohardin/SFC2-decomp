#include "unsorted/tDamageControlGroupSystem.h"

// MATCH-ONLY: the original's body is empty (vftable store, then the base destructor); both addresses verify exact.
// FUNCTION: STARFLEETOP 0x00438c3d
// MATCH-ONLY: empty body, as above.
// FUNCTION: STARFLEETOP 0x00438c59
tDamageControlGroupSystem::~tDamageControlGroupSystem()
{
}

// FUNCTION: STARFLEETOP 0x00438cd0
void tDamageControlGroupSystem::vfunction39(float param_1)
{
	if (field_58 != 0)
		field_58->vfunction39(param_1);
}
