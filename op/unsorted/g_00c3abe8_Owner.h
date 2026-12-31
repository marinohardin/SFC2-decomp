//	g_00c3abe8_Owner.h: the static member at 0x00c3abe8.
// Evidence:  calls (original name and file unknown)

#ifndef g_00c3abe8_Owner_h
#define g_00c3abe8_Owner_h 1

#include <vector>
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the class is not recovered; the guarded destructor shows a static member. The vector
// is destroyed through the folded 0x00571a7a, so it is declared as that claim's type.
class g_00c3abe8_Owner
{
public:
	static fn_005717f7_vector g_00c3abe8;
};

#endif // g_00c3abe8_Owner_h
