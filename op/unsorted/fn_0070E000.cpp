// Unit:      unsorted/fn_0070E000.cpp
// Functions: 0x0070e110 to 0x0070e230, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070e230
void fn_0070e230()
{
	atexit(fn_004bd431);
}
