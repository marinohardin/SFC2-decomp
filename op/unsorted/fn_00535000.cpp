// Unit:      unsorted/fn_00535000.cpp
// Functions: 0x005351c1 to 0x005354fe, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0053550a is not defined in a unit yet.
void fn_0053550a();

// FUNCTION: STARFLEETOP 0x005354fe
void fn_005354fe()
{
	atexit(fn_0053550a);
}
