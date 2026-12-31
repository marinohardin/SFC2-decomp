#ifndef G_00C39D68_OWNER_H
#define G_00C39D68_OWNER_H

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a static data member (its atexit destructor tests a guard byte); the class that
// owns it is not known.
class g_00c39d68_Owner
{
public:
	static tOptex g_00c39d68;
};

#endif
