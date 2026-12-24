// Unit:      unsorted/fn_0046995A.cpp
// Functions: 0x0046995a to 0x00469c84, 12 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTigerQ3Glue.h"
#include "unsorted/fn_0090db88_owner.h"
#include "unsorted/tObject_0092deb4.h"
// The class is in unsorted/tTigerQ3Glue.h; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x0046995e
void fn_0090db88_owner::fn_0046995e()
{
	if (!gObject_0092deb4->vfunction57())
		m_1c = 1;
}

// FUNCTION: STARFLEETOP 0x00469a78
// FUNCTION: STARFLEETOP 0x00469a6e
tTigerQ3Glue g_0090db70;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00469aae is not defined in a unit yet.
void fn_00469aae();

// FUNCTION: STARFLEETOP 0x00469aa2
void fn_00469aa2()
{
	atexit(fn_00469aae);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00469bef is not defined in a unit yet.
void fn_00469bef();

// FUNCTION: STARFLEETOP 0x00469be3
void fn_00469be3()
{
	atexit(fn_00469bef);
}
