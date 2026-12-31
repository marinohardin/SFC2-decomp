// Unit:      unsorted/fn_006F5730.cpp
// Functions: 0x006f5730 to 0x006f5810, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "Common/DynamicAllocator.h"

// FUNCTION: STARFLEETOP 0x006f5730
void tAllocatedClass::mSetAllocatorID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f5760
void fn_006f5760()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f851; its name is not known.
// FUNCTION: STARFLEETOP 0x006f57a0
// FUNCTION: STARFLEETOP 0x006f5790
// FUNCTION: STARFLEETOP 0x006f5780
fn_0074d41f_Object g_00c7f851;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f850; its name is not known.
// FUNCTION: STARFLEETOP 0x006f57e0
// FUNCTION: STARFLEETOP 0x006f57d0
// FUNCTION: STARFLEETOP 0x006f57c0
fn_0074d8ad_Object g_00c7f850;

// 0x006f5800, 0x006f5810 and 0x006f5820 belong to the definition of fHeartbeatTimerData in
// Common/Timer/HeartbeatTimer.cpp.
