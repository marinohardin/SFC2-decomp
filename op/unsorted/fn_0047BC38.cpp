// Unit:      unsorted/fn_0047BC38.cpp
// Functions: 0x0047bc38 to 0x0047bc58, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the type of this global is unknown.
extern char g_00913238;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_00913238.
// FUNCTION: STARFLEETOP 0x0047bc58
char *fn_0047bc58()
{
	return &g_00913238;
}
