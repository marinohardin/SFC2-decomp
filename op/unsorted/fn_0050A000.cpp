// Unit:      unsorted/fn_0050A000.cpp
// Functions: 0x0050a233 to 0x0050a25d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0050a25d_objg00967c68.h"






extern fn_0050a25d_objg00967c68 g_00967c68;

#include "unsorted/fn_0050a25d.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of the global at 0x00967c68; its destructor wrapper at
// 0x0050a253 is not defined in a unit yet.
void fn_0050a253();

// FUNCTION: STARFLEETOP 0x0050a247
void fn_0050a247()
{
	atexit(fn_0050a253);
}

// FUNCTION: STARFLEETOP 0x0050a25d
void fn_0050a25d( int *view )
{
	g_00967c68.fn_00509f99((int)view);
}
