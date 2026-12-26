// Unit:      unsorted/tETrait_Creator_PlasmaVent.cpp
// Functions: 0x00537b6f to 0x00537b87, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator_PlasmaVent.h"
#include "unsorted/tETrait_PlasmaVent.h"

extern const char *g_0085aec4;	// HYPOTHESIS: the class name string pointer

// MATCH-ONLY: the deleting destructor is compiler-made; the constructor below emits the vftable.
// FUNCTION: STARFLEETOP 0x0053696a ??_GtETrait_Creator_PlasmaVent@@UAEPAXI@Z

// The original's adds nothing to the base's but the vftable store.
// FUNCTION: STARFLEETOP 0x00537b6f
tETrait_Creator_PlasmaVent::tETrait_Creator_PlasmaVent()
{
}

// FUNCTION: STARFLEETOP 0x00537b81
const char *tETrait_Creator_PlasmaVent::fn_00537b81()
{
	return g_0085aec4;
}

// FUNCTION: STARFLEETOP 0x00537b87
tETrait_PlasmaVent *tETrait_Creator_PlasmaVent::fn_00537b87()
{
	return new tETrait_PlasmaVent();
}
