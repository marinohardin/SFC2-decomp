// Unit:      unsorted/fn_00430C76.cpp
// Functions: 0x00430c76 to 0x00430fe1, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00430d5b is not defined in a unit yet.
void fn_00430d5b();

// FUNCTION: STARFLEETOP 0x00430d4f
void fn_00430d4f()
{
	atexit(fn_00430d5b);
}
