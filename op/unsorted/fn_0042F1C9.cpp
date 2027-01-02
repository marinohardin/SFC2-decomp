// Unit:      unsorted/fn_0042F1C9.cpp
// Functions: 0x0042f1c9 to 0x0042f230, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSphere.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: tMatrix declares no destructor here.
// FUNCTION: STARFLEETOP 0x0042f19c
void fn_0042f19c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008f58c8; its name is not known.
// FUNCTION: STARFLEETOP 0x0042f1ad
tMatrix g_008f58c8;

// HYPOTHESIS: the sphere every sun draws (unsorted/tSphere.h). Its atexit registration is
// fn_0042f1ff below.
// FUNCTION: STARFLEETOP 0x0042f1c9
tSphere g_008f5890;

// The compiler's deleting destructor of tSphere, emitted with the vftable.
// FUNCTION: STARFLEETOP 0x0042f1dd ??_GtSphere@@UAEPAXI@Z

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit call for a global; neither the global nor its class is identified.
void fn_0042f20b();

// FUNCTION: STARFLEETOP 0x0042f1ff
void fn_0042f1ff()
{
	atexit(fn_0042f20b);
}

extern char g_008f5889;

// HYPOTHESIS: the atexit destructor of the sphere, written out with its guard bit (0x008f5889).
// FUNCTION: STARFLEETOP 0x0042f20b
void fn_0042f20b()
{
	if( !( g_008f5889 & 1 ) )
	{
		g_008f5889 |= 1;
		g_008f5890.tSphere::~tSphere();
	}
}
