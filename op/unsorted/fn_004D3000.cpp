// Unit:      unsorted/fn_004D3000.cpp
// Functions: 0x004d3008 to 0x004d30b8, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

#include "Tiger/tvectormath.h"
#include "unsorted/fn_0055fe12_value.h"

extern "C" int atexit(void (*func)(void));

// The key types of unsorted/fn_004D2000.cpp's two maps.
struct fn_004d2c20_key;
struct fn_004d2cca_key;

// HYPOTHESIS: the library's _Construct for the first map's value, copied by 0x0055fe12.
// FUNCTION: STARFLEETOP 0x004d3008
void fn_004d3008(fn_004d2c20_key* dest, const fn_004d2c20_key& src)
{
	new ((void*)dest) fn_0055fe12_value(*(const fn_0055fe12_value*)&src);
}

// HYPOTHESIS: the same for the second map.
// FUNCTION: STARFLEETOP 0x004d3035
void fn_004d3035(fn_004d2cca_key* dest, fn_004d2cca_key* src)
{
	new ((void*)dest) fn_0055fe12_value(*(const fn_0055fe12_value*)src);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x004d30a0
void fn_004d30a0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x004d30ac
void fn_004d30ac()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x004d30b8
void fn_004d30b8()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global tMatrix at 0x0092dec0; its name is not known.
// FUNCTION: STARFLEETOP 0x004d30c9
tMatrix g_0092dec0;
