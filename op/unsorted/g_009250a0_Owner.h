#pragma once

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the atexit destructor of 0x009250a0 (0x004c0244) tests a guard bit, so the original
// is a static data member; its class is not known.
class g_009250a0_Owner
{
public:
	static tMinMaxFloat g_009250a0;
};
