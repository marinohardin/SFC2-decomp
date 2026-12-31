#pragma once

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the atexit destructor of 0x00925050 (0x004c0587) tests a guard bit, so the original
// is a static data member; its class is not known.
class g_00925050_Owner
{
public:
	static tMinMaxFloat g_00925050;
};
