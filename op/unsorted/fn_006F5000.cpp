// Unit:      unsorted/fn_006F5000.cpp
// Functions: 0x006f5040 to 0x006f53a0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/Thread/ThreadPool.h"

// The library's pop_back; the destroy leaves no code, since a queued item has no destructor.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f51a0
template<> void std::deque<tThreadPool::tWork>::pop_back()
{
	if( !empty() )
	{
		if( --_Size == 0 )
		{
			_Offset = 0;
		}
	}
}

// The deleting destructor of tCleanupGlobalPointer<tThreadPool>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x006f5280 ??_G?$tCleanupGlobalPointer@VtThreadPool@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< tThreadPool >;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f835; its name is not known.
// FUNCTION: STARFLEETOP 0x006f5330
// FUNCTION: STARFLEETOP 0x006f5320
// FUNCTION: STARFLEETOP 0x006f5310
fn_0074d41f_Object g_00c7f835;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f834; its name is not known.
// FUNCTION: STARFLEETOP 0x006f5370
// FUNCTION: STARFLEETOP 0x006f5360
// FUNCTION: STARFLEETOP 0x006f5350
fn_0074d8ad_Object g_00c7f834;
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

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper it registers is not defined in a unit yet.
void fn_006f53b0();

// FUNCTION: STARFLEETOP 0x006f53a0
void fn_006f53a0()
{
	atexit(fn_006f53b0);
}
