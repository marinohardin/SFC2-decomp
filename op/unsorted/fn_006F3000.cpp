// Unit:      unsorted/fn_006F3000.cpp
// Functions: 0x006f3860 to 0x006f3960, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/Thread/ThreadPool.h"

extern "C" int atexit(void (*func)(void));

void fn_006f3880();

// HYPOTHESIS: returns 0, as the original's cleared eax shows; the table's symbol says void.
// FUNCTION: STARFLEETOP 0x006f3870
int fn_006f3870()
{
	atexit(fn_006f3880);
	return 0;
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f781; its name is not known.
// FUNCTION: STARFLEETOP 0x006f38b0
fn_0074d41f_Object g_00c7f781;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f38d0 is not defined in a unit yet.
void fn_006f38d0();

// FUNCTION: STARFLEETOP 0x006f38c0
void fn_006f38c0()
{
	atexit(fn_006f38d0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f780; its name is not known.
// FUNCTION: STARFLEETOP 0x006f3910
// FUNCTION: STARFLEETOP 0x006f3900
// FUNCTION: STARFLEETOP 0x006f38f0
fn_0074d8ad_Object g_00c7f780;

// HYPOTHESIS: the member's name, after tDynamicAllocator's.
// FUNCTION: STARFLEETOP 0x006f3960
// FUNCTION: STARFLEETOP 0x006f3950
// FUNCTION: STARFLEETOP 0x006f3930
tCleanupGlobalPointer< tThreadPool > tThreadPool::fCleanupSingletion = &tThreadPool::fThreadPool;
