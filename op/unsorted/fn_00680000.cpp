// Unit:      unsorted/fn_00680000.cpp
// Functions: 0x00680100 to 0x00680120, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00680130 is not defined in a unit yet.
void fn_00680130();

// FUNCTION: STARFLEETOP 0x00680120
void fn_00680120()
{
	atexit(fn_00680130);
}
