// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004DF5FC.cpp
// Functions: 0x004df5fc to 0x004df5fc, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the types of these globals are unknown; they lie 8 bytes apart, and the function adds up
// their addresses, as if only to keep the linker from dropping them.
extern char g_0092ecf0[];
extern char g_0092ecf8[];

// FUNCTION: STARFLEETOP 0x004df5fc
int fn_004df5fc()
{
	return (int)g_0092ecf0 + (int)g_0092ecf8;
}
