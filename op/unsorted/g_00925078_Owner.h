#pragma once

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the atexit destructor of 0x00925078 (0x004c0618) tests a guard bit, so the original
// is a static data member; its class is not known.
class g_00925078_Owner
{
public:
	static tMinMaxFloat g_00925078;
};
