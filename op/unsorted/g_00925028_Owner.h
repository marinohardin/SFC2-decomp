#pragma once

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the atexit destructor of 0x00925028 (0x004c06d9) tests a guard bit, so the original
// is a static data member; its class is not known.
class g_00925028_Owner
{
public:
	static tMinMaxFloat g_00925028;
};
