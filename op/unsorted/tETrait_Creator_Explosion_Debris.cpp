// Unit:      unsorted/tETrait_Creator_Explosion_Debris.cpp
// Functions: 0x005372d9 to 0x005372f1, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_Explosion_Debris.h"
#include "unsorted/tETrait_Explosion_Debris.h"

extern const char *g_0085ae44;	// HYPOTHESIS: the class name string pointer

// The original's adds nothing to the base's but the vftable store.
// FUNCTION: STARFLEETOP 0x005372d9
tETrait_Creator_Explosion_Debris::tETrait_Creator_Explosion_Debris()
{
}

// FUNCTION: STARFLEETOP 0x005372eb
const char *tETrait_Creator_Explosion_Debris::fn_005372eb()
{
	return g_0085ae44;
}

// FUNCTION: STARFLEETOP 0x005372f1
tETrait_Explosion_Debris* fn_005372f1()
{
	return new tETrait_Explosion_Debris();
}
