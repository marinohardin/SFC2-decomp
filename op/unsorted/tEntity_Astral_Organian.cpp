//	tEntity_Astral_Organian.cpp: tEntity_Astral_Organian, an astral entity.

#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_Organian.h"

// HYPOTHESIS: the original derives this class from tEntity_Astral, whose inline destructor
// shows in 0x004118d6 (the second virtual table store, 0x0079609c); that class is declared only
// inside unsorted/fn_00411790.cpp, so until it has a header the base here is tPhysicalEntity and
// the member at 0x1bc, which is tEntity_Astral's, is repeated.
class tEntity_Astral_Organian : public tPhysicalEntity
{
public:
	virtual ~tEntity_Astral_Organian();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int

	tFx_Organian *field_0x1bc;
};

// FUNCTION: STARFLEETOP 0x004118b6
int tEntity_Astral_Organian::vfunction18()
{
	return 0x1c;
}

// FUNCTION: STARFLEETOP 0x004118ba
// FUNCTION: STARFLEETOP 0x004118d6
tEntity_Astral_Organian::~tEntity_Astral_Organian()
{
	if (field_0x1bc)
	{
		field_0x1bc->vfunction10();
		field_0x1bc = 0;
	}
}
