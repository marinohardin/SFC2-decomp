// Unit:      unsorted/fn_00539000.cpp
// Functions: 0x005390a6 to 0x00539189, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005390bc is not defined in a unit yet.
void fn_005390bc();

// FUNCTION: STARFLEETOP 0x005390b0
void fn_005390b0()
{
	atexit(fn_005390bc);
}

// HYPOTHESIS: the values read once from the HexValues settings by tMetaMapHex::tMetaMapHex; their names are not known.
// FUNCTION: STARFLEETOP 0x005390ed
// FUNCTION: STARFLEETOP 0x005390d0
std::vector< long > g_00c38488;

// FUNCTION: STARFLEETOP 0x0053913b
// FUNCTION: STARFLEETOP 0x0053911e
std::vector< long > g_00c38470;

// FUNCTION: STARFLEETOP 0x00539189
// FUNCTION: STARFLEETOP 0x0053916c
std::vector< float > g_00c38460;
