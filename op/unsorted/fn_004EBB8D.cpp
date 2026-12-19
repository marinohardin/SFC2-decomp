// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004EBB8D.cpp
// Functions: 0x004ebb8d to 0x004ebb8d, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the types of these globals are unknown; they lie 8 bytes apart, and the function adds up
// their addresses, as if only to keep the linker from dropping them.
extern char g_0092f218[];
extern char g_0092f220[];

// FUNCTION: STARFLEETOP 0x004ebb8d
int fn_004ebb8d()
{
	return (int)g_0092f218 + (int)g_0092f220;
}
