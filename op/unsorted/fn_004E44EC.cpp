// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004E44EC.cpp
// Functions: 0x004e44ec to 0x004e44ec, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the types of these globals are unknown; they lie 8 bytes apart, and the function adds up
// their addresses, as if only to keep the linker from dropping them.
extern char g_0092eec0[];
extern char g_0092eec8[];
extern char g_0092eed0[];
extern char g_0092eed8[];
extern char g_0092eee0[];
extern char g_0092eee8[];
extern char g_0092eef0[];
extern char g_0092eef8[];
extern char g_0092ef00[];

// FUNCTION: STARFLEETOP 0x004e44ec
int fn_004e44ec()
{
	return (int)g_0092eec0 + (int)g_0092eec8 + (int)g_0092eed0 + (int)g_0092eed8 + (int)g_0092eee0 + (int)g_0092eee8 + (int)g_0092eef0 + (int)g_0092eef8 + (int)g_0092ef00;
}
