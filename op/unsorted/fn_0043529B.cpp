// Unit:      unsorted/fn_0043529B.cpp
// Functions: 0x0043529b to 0x004352f7, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435303 is not defined in a unit yet.
void fn_00435303();

// FUNCTION: STARFLEETOP 0x004352f7
void fn_004352f7()
{
	atexit(fn_00435303);
}
