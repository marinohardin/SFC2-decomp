#ifndef G_00C3A138_OWNER_H
#define G_00C3A138_OWNER_H

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the optex at 0x00c3a138 is a static data member, as its destructor at exit
// (0x006023a9) is guarded; the class that owns it and its name are not known.
class g_00c3a138_Owner
{
public:
	static tOptex g_00c3a138;
};

#endif
