// Unit:      unsorted/fn_0067C310.cpp
// Functions: 0x0067c310 to 0x0067cb40, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0067cb50 is not defined in a unit yet.
void fn_0067cb50();

// FUNCTION: STARFLEETOP 0x0067cb40
void fn_0067cb40()
{
	atexit(fn_0067cb50);
}
