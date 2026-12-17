// Unit:      unsorted/fn_005DF000.cpp
// Functions: 0x005df025 to 0x005df025, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005df031 is not defined in a unit yet.
void fn_005df031();

// FUNCTION: STARFLEETOP 0x005df025
void fn_005df025()
{
	atexit(fn_005df031);
}
