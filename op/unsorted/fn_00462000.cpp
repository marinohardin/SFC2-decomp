// Unit:      unsorted/fn_00462000.cpp
// Functions: 0x00462fd2 to 0x00462fd8, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the type of this global is unknown.
extern char g_0090d340;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_0090d340.
// FUNCTION: STARFLEETOP 0x00462fd2
char *fn_00462fd2()
{
	return &g_0090d340;
}
