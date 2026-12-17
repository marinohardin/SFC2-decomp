// Unit:      unsorted/fn_004C022E.cpp
// Functions: 0x004c022e to 0x004c0238, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004c0244 is not defined in a unit yet.
void fn_004c0244();

// FUNCTION: STARFLEETOP 0x004c0238
void fn_004c0238()
{
	atexit(fn_004c0244);
}
