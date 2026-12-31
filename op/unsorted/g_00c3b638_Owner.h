#ifndef UNSORTED_G_00C3B638_OWNER_H
#define UNSORTED_G_00C3B638_OWNER_H

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the class that owns the empty string at 0x00c3b638 is not known. The guard its
// destructor at 0x00618d40 tests shows that it is a static member.
class g_00c3b638_Owner
{
public:
	static fn_0060f640_str g_00c3b638;
};

#endif
