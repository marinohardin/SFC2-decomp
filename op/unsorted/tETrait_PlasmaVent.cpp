#include "unsorted/tETrait_PlasmaVent.h"

extern const char *g_0085aec4;	// HYPOTHESIS: the class name string pointer

// FUNCTION: STARFLEETOP 0x005374a7
const char *tETrait_PlasmaVent::vfunction6()
{
	return g_0085aec4;
}

// MATCH-ONLY: defining a constructor makes the unit emit the vtable and the deleting destructor;
// the real one (0x005373f2) is not recovered, so this is unclaimed and not its body.
tETrait_PlasmaVent::tETrait_PlasmaVent()
{
}

// MATCH-ONLY: the body is empty because the class's own destructor does nothing; the deleting
// destructor then calls tETrait::~tETrait (0x005374c9, unclaimed here).
// FUNCTION: STARFLEETOP 0x005374ad
tETrait_PlasmaVent::~tETrait_PlasmaVent()
{
}
