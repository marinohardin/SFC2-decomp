#include "unsorted/tETrait_PlasmaVent.h"
#include "unsorted/tETrait_Creator.h"

float fn_0069b0e0();	// HYPOTHESIS: a random value in [0, 1)
extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern float g_007969c0;	// 5.0f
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

// The class's own destructor does nothing; the inlined tETrait::~tETrait leaves only the store
// of the base vftable (0x005374c9), which the deleting destructor (0x005374ad) calls.
// FUNCTION: STARFLEETOP 0x005374ad
// FUNCTION: STARFLEETOP 0x005374c9
tETrait_PlasmaVent::~tETrait_PlasmaVent()
{
}

// FUNCTION: STARFLEETOP 0x00537a9c
int tETrait_PlasmaVent::vfunction5(int aMode, tPoint3 *aPoint, float *aValue)
{
	switch (aMode)
	{
	case 1:
	{
		field_1c58 = *aValue * 0.5f;
		field_1c4c = aPoint[0];
		field_1c34 = aPoint[1];
		field_1c68 = 1.0 / ((fn_0069b0e0() + 1.0f) * g_007969c0);
		double now = g_00c7c150;
		field_1c70 = now;
		field_1c80 = now;
		field_1c78 = now;
		break;
	}
	case 0x1000:
		field_1c88 = aPoint;
		field_1c8c = aValue;
		break;
	}
	return 1;
}

// RTTI: tETrait_Creator_PlasmaVent, derived from tETrait_Creator; its constructor is 0x00537b6f
// and slot 1 (0x00537b87) allocates a tETrait_PlasmaVent.
class tETrait_Creator_PlasmaVent : public tETrait_Creator
{
public:
	tETrait_Creator_PlasmaVent();
};

// HYPOTHESIS: the name; the one instance (0x00c32200) registers the creator at startup.
// FUNCTION: STARFLEETOP 0x00537b4f
tETrait_Creator_PlasmaVent g_00c32200;
