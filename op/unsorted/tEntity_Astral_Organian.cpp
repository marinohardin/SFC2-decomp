//	tEntity_Astral_Organian.cpp: tEntity_Astral_Organian, an astral entity.

#include "unsorted/tEntity_Astral.h"
#include "unsorted/tFx_Organian.h"

class tEntity_Astral_Organian : public tEntity_Astral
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
