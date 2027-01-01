#pragma once

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a static optex member at 0x00c39900; its class and name are not known.
class g_00c39900_Owner
{
public:
	static tOptex g_00c39900;
};
