// Unit:      unsorted/fn_00726FD0.cpp
// Functions: 0x00726fd0 to 0x00726fe0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00726ff0 is not defined in a unit yet.
void fn_00726ff0();

// FUNCTION: STARFLEETOP 0x00726fe0
void fn_00726fe0()
{
	atexit(fn_00726ff0);
}
