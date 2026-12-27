// Unit:      unsorted/tETrait_Creator_ElectricSpark.cpp
// Functions: 0x00536eae to 0x00536ec6, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_ElectricSpark.h"
#include "unsorted/tETrait_ElectricSpark.h"

extern const char *g_0085ad90;	// HYPOTHESIS: the class name string pointer

// The original's adds nothing to the base's but the vftable store.
// FUNCTION: STARFLEETOP 0x00536eae
tETrait_Creator_ElectricSpark::tETrait_Creator_ElectricSpark()
{
}

// FUNCTION: STARFLEETOP 0x00536ec0
const char *tETrait_Creator_ElectricSpark::fn_00536ec0()
{
	return g_0085ad90;
}

// FUNCTION: STARFLEETOP 0x00536ec6
tETrait_ElectricSpark *tETrait_Creator_ElectricSpark::fn_00536ec6()
{
	return new tETrait_ElectricSpark();
}
