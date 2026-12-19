// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004DC195.cpp
// Functions: 0x004dc195 to 0x004dc195, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the types of these globals are unknown; they lie 8 bytes apart, and the function adds up
// their addresses, as if only to keep the linker from dropping them.
extern char g_0092eba0[];
extern char g_0092eba8[];
extern char g_0092ebb0[];
extern char g_0092ebb8[];
extern char g_0092ebc0[];
extern char g_0092ebc8[];
extern char g_0092ebd0[];
extern char g_0092ebd8[];
extern char g_0092ebe0[];
extern char g_0092ebe8[];

// FUNCTION: STARFLEETOP 0x004dc195
int fn_004dc195()
{
	return (int)g_0092eba0 + (int)g_0092eba8 + (int)g_0092ebb0 + (int)g_0092ebb8 + (int)g_0092ebc0 + (int)g_0092ebc8 + (int)g_0092ebd0 + (int)g_0092ebd8 + (int)g_0092ebe0 + (int)g_0092ebe8;
}
