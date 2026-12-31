#ifndef G_00C39E10_OWNER_H
#define G_00C39E10_OWNER_H

#include "unsorted/fn_00600208_string.h"

// HYPOTHESIS: a static data member (its atexit destructor tests a guard byte); the class that
// owns it is not known.
class g_00c39e10_Owner
{
public:
	static fn_00600208_string g_00c39e10;
};

#endif
