// Unit:      unsorted/fn_0049926F.cpp
// Functions: 0x0049926f to 0x0049926f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0049927b is not defined in a unit yet.
void fn_0049927b();

// FUNCTION: STARFLEETOP 0x0049926f
void fn_0049926f()
{
	atexit(fn_0049927b);
}
