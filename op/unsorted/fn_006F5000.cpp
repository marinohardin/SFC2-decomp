// Unit:      unsorted/fn_006F5000.cpp
// Functions: 0x006f5040 to 0x006f53a0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/ThreadPool.h"

// The deleting destructor of tCleanupGlobalPointer<tThreadPool>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x006f5280 ??_G?$tCleanupGlobalPointer@VtThreadPool@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< tThreadPool >;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c7f828;
extern int g_00c7f82c;

class fn_006f5390_owner
{
public:
	void fn_006f5390();
};

// FUNCTION: STARFLEETOP 0x006f5390
void fn_006f5390_owner::fn_006f5390()
{
	g_00c7f828 = 0;
	g_00c7f82c = 0;
}
