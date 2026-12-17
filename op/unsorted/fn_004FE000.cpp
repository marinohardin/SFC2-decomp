// Unit:      unsorted/fn_004FE000.cpp
// Functions: 0x004fe128 to 0x004fe1f1, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004fe13e is not defined in a unit yet.
void fn_004fe13e();

// FUNCTION: STARFLEETOP 0x004fe132
void fn_004fe132()
{
	atexit(fn_004fe13e);
}
