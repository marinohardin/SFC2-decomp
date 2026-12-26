// Unit:      unsorted/tETrait_Creator_Explosion.cpp
// Functions: 0x005370a7 to 0x005370bf, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_Explosion.h"
#include "unsorted/tETrait_Explosion.h"

extern const char *g_0085adf0;	// HYPOTHESIS: the class name string pointer

// The original's adds nothing to the base's but the vftable store.
// FUNCTION: STARFLEETOP 0x005370a7
tETrait_Creator_Explosion::tETrait_Creator_Explosion()
{
}

// FUNCTION: STARFLEETOP 0x005370b9
const char *tETrait_Creator_Explosion::fn_005370b9()
{
	return g_0085adf0;
}

// FUNCTION: STARFLEETOP 0x005370bf
tETrait_Explosion* fn_005370bf()
{
	return new tETrait_Explosion();
}
