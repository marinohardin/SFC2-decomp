// Unit:      unsorted/fn_00410BFD.cpp
// Functions: 0x00410bfd to 0x00410c3c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: the original derives this class from tEntity_Astral (whose destructor is
// 0x00410c58), with an inline constructor; that class is declared only inside
// unsorted/fn_00411790.cpp, so until it has a header the base here is tPhysicalEntity and the
// member at 0x1bc, which is tEntity_Astral's, is repeated.
class tEntity_Astral_Sun : public tPhysicalEntity
{
public:
	tEntity_Astral_Sun();
	virtual ~tEntity_Astral_Sun();
	virtual int vfunction18();

	int field_0x1bc;
	double field_0x1c0;
	double field_0x1c8;
};

// FUNCTION: STARFLEETOP 0x00410bfd
tEntity_Astral_Sun::tEntity_Astral_Sun()
{
	field_0x1c8 = 0.0;
	fProperties |= 0xb;
	fClassification |= 0x10;
	field_0x1c0 = 0.0;
	field_0x1b4 = field_0x1b8 = 0x7d000;
}

// FUNCTION: STARFLEETOP 0x00410c38
int tEntity_Astral_Sun::vfunction18()
{
	return 0x16;
}
