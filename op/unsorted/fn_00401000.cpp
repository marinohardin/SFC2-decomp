// Unit:      unsorted/fn_00401000.cpp
// Functions: 0x0040135f to 0x0040135f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tApplication.h"	// g_p008cc580

extern char g_008930a0;	// HYPOTHESIS: set once the two settings have been read
extern char g_008930a1;	// HYPOTHESIS: multiple instances are allowed
extern char g_008930a2;	// HYPOTHESIS: graphics are disabled

// FUNCTION: STARFLEETOP 0x0040135f
bool fn_0040135f()
{
	if (!g_008930a0)
	{
		g_008930a0 = 1;
		int noGraphics = g_p008cc580->vfunction5("3D","disablegraphics", 0);
		int multiple = g_p008cc580->vfunction5("Debug", "multipleinstances", 0);
		if (noGraphics)
			g_008930a2 = 1;
		if (multiple)
			g_008930a1 = 1;
	}
	if (!g_008930a1 && !g_008930a2)
		return true;
	return false;
}
