#include "unsorted/tObject_0040ce21.h"

// The class is in unsorted/tFx_Tractor.h; empty lines keep the line numbers.
#include "unsorted/tFx_Tractor.h"






// FUNCTION: STARFLEETOP 0x0050786e
tFx_Tractor* fn_0050786e()
{
	static tObject_0040ce21 marker("Let's haul it!");
	return new tFx_Tractor;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x005078ca _$E2

#include <stdlib.h>
#include "Tiger/tvectormath.h"

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a library static's exit destructor; which static
// is not known.
// FUNCTION: STARFLEETOP 0x005078e0
void fn_005078e0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00967a00; its name is not known.
// FUNCTION: STARFLEETOP 0x005078f1
tMatrix g_00967a00;

extern char g_00967a44;

// FUNCTION: STARFLEETOP 0x00507903
void fn_00507903()
{
	g_00967a44 = 1;
}
