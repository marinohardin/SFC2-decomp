// Unit:      unsorted/tFx_Corpses.cpp
// Functions: 0x004ed8b7 to 0x004ed970, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Corpses.h"

extern float g_007a98c4;
float fn_0069b0e0();	// HYPOTHESIS: frand (the exe's relocation evidence names it so)
void fn_004ed88c();		// unsorted/fn_004ED000.cpp: loads the splat texture once

// FUNCTION: STARFLEETOP 0x004ed8b7
tFx_Corpses::tFx_Corpses()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
	for (int i = 0; i < 60; i++)
	{
		field_30[i] = tPoint3(fn_0069b0e0() * g_007a98c4 - g_007a98c4 * 0.5f,
		                      fn_0069b0e0() * g_007a98c4 - g_007a98c4 * 0.5f,
		                      fn_0069b0e0() * g_007a98c4 - g_007a98c4 * 0.5f);
	}
	fn_004ed88c();
}

// FUNCTION: STARFLEETOP 0x004ed970
float tFx_Corpses::vfunction14()
{
	return g_007a98c4 * 0.25f;
}
