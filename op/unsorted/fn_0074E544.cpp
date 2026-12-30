// Unit:      unsorted/fn_0074E544.cpp
// Functions: 0x0074e544 to 0x0074eff0, 27 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

// HYPOTHESIS: the shared cleanup registered at exit, as at 0x005fbc4c.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0074e544
void fn_0074e544()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0074e550
void fn_0074e550()
{
	atexit(fn_004bd431);
}

#include <new>

// HYPOTHESIS: the guarded object at 0x00c80740 uses the bad_alloc constructor
// at 0x0074e5a7. The throw copies it through 0x0074e604.
// FUNCTION: STARFLEETOP 0x0074e55c
void fn_0074e55c()
{
	static const std::bad_alloc g_00c80740("bad allocation");
	throw g_00c80740;
}
