#ifndef G_00C39A10_OWNER_H
#define G_00C39A10_OWNER_H

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the global optex at 0x00c39a10 is a static data member (its atexit destructor,
// 0x005fc075, tests a guard byte); neither the class's name nor the member's is known.
class g_00c39a10_Owner
{
public:
	static tOptex g_00c39a10;
};

#endif
