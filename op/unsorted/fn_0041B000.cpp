// Unit:      unsorted/fn_0041B000.cpp
// Functions: 0x0041b232 to 0x0041b528, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>

#include "unsorted/fn_00406887_Base.h"
#include "unsorted/fn_00402b90_Obj.h"

extern "C" int atexit(void (*func)(void));

extern fn_00402b90_Obj* g_008e0dc0;
void fn_0041b2a1();

// HYPOTHESIS: the facet registration of 0x0040678d, for another library-owned facet.
// FUNCTION: STARFLEETOP 0x0041b253
fn_00402b90_Obj* fn_0041b253(fn_00402b90_Obj* p)
{
	std::_Lockit lock;
	g_008e0dc0 = p;
	p->fn_00402b90();
	atexit(fn_0041b2a1);
	return p;
}

// HYPOTHESIS: the release of the object at g_008e0dc0, as 0x0040696e.
// FUNCTION: STARFLEETOP 0x0041b2a1
void fn_0041b2a1()
{
	std::_Lockit lock;
	fn_00406887_Base* p = g_008e0dc0->fn_00402b3a();
	delete p;
	g_008e0dc0 = 0;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b33f
void fn_0041b33f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b34b
void fn_0041b34b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b357
void fn_0041b357()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0041b363
void fn_0041b363()
{
	atexit(fn_004bd431);
}
