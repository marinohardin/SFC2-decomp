#ifndef G_00C39730_OWNER_H
#define G_00C39730_OWNER_H

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the global optex at 0x00c39730 is a static data member (its atexit destructor,
// 0x005f1d0c, tests a guard byte); neither the class's name nor the member's is known.
class g_00c39730_Owner
{
public:
	static tOptex g_00c39730;
};

#endif
