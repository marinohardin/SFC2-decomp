// Unit:      unsorted/fn_0050A000.cpp
// Functions: 0x0050a233 to 0x0050a25d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0050a25d_objg00967c68.h"






// FUNCTION: STARFLEETOP 0x0050a233
fn_0050a25d_objg00967c68 g_00967c68;

// FUNCTION: STARFLEETOP 0x0050a23d
fn_0050a25d_objg00967c68::fn_0050a25d_objg00967c68()
{
	field_1068 = false;
}

#include "unsorted/fn_0050a25d.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of the global at 0x00967c68, and its destructor wrapper.
void fn_0050a253();
void fn_005d80e0( void * );

// FUNCTION: STARFLEETOP 0x0050a247
void fn_0050a247()
{
	atexit(fn_0050a253);
}

// MATCH-ONLY: the empty body at 0x005d80e0, called with the object in ecx, as a destructor is.
// FUNCTION: STARFLEETOP 0x0050a253
void fn_0050a253()
{
	typedef void (__fastcall *fn_005d80e0_Call)( void * );
	((fn_005d80e0_Call)fn_005d80e0)( &g_00967c68 );
}

// FUNCTION: STARFLEETOP 0x0050a25d
void fn_0050a25d( int *view )
{
	g_00967c68.fn_00509f99((tView3D *)view);
}
