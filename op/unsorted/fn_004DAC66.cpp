// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004DAC66.cpp
// Functions: 0x004dac66 to 0x004dac66, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the types of these globals are unknown; they lie 8 bytes apart, and the function adds up
// their addresses, as if only to keep the linker from dropping them.
extern char g_0092eb28[];
extern char g_0092eb30[];
extern char g_0092eb38[];
extern char g_0092eb40[];
extern char g_0092eb48[];

// FUNCTION: STARFLEETOP 0x004dac66
int fn_004dac66()
{
	return (int)g_0092eb28 + (int)g_0092eb30 + (int)g_0092eb38 + (int)g_0092eb40 + (int)g_0092eb48;
}
