// Unit:      unsorted/fn_00675D60.cpp
// Functions: 0x00675d60 to 0x00675d90, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00675d80 is not defined in a unit yet.
void fn_00675d80();

// FUNCTION: STARFLEETOP 0x00675d70
void fn_00675d70()
{
	atexit(fn_00675d80);
}
