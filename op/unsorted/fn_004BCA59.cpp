// Unit:      unsorted/fn_004BCA59.cpp
// Functions: 0x004bca59 to 0x004bca59, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bca65 is not defined in a unit yet.
void fn_004bca65();

// FUNCTION: STARFLEETOP 0x004bca59
void fn_004bca59()
{
	atexit(fn_004bca65);
}
