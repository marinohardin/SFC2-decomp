// Unit:      unsorted/fn_00536000.cpp
// Functions: 0x005368fb to 0x0053691b, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00536911 is not defined in a unit yet.
void fn_00536911();

// FUNCTION: STARFLEETOP 0x00536905
void fn_00536905()
{
	atexit(fn_00536911);
}
