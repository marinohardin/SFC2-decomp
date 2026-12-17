// Unit:      unsorted/fn_0040C000.cpp
// Functions: 0x0040c211 to 0x0040c21b, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0040c227 is not defined in a unit yet.
void fn_0040c227();

// FUNCTION: STARFLEETOP 0x0040c21b
void fn_0040c21b()
{
	atexit(fn_0040c227);
}
