// Unit:      unsorted/fn_00537000.cpp
// Functions: 0x00537087 to 0x00537091, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0053709d is not defined in a unit yet.
void fn_0053709d();

// FUNCTION: STARFLEETOP 0x00537091
void fn_00537091()
{
	atexit(fn_0053709d);
}
