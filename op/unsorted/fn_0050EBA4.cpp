// Unit:      unsorted/fn_0050EBA4.cpp
// Functions: 0x0050eba4 to 0x0050ebc4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0050ebba is not defined in a unit yet.
void fn_0050ebba();

// FUNCTION: STARFLEETOP 0x0050ebae
void fn_0050ebae()
{
	atexit(fn_0050ebba);
}
