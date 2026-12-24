//	tEntity_Astral_Pulsar.cpp: tEntity_Astral_Pulsar, an astral entity.

#include "unsorted/tEntity_Astral.h"
#include "unsorted/tFx_Pulsar.h"

class tEntity_Astral_Pulsar : public tEntity_Astral
{
public:
	virtual ~tEntity_Astral_Pulsar();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
	virtual void vfunction67(tEntity_Astral *aOther);

	// HYPOTHESIS: the effect, as tEntity_Astral_Organian's member at 0x1bc.
	tFx_Pulsar *field_0x1bc;
};

// FUNCTION: STARFLEETOP 0x00411995
int tEntity_Astral_Pulsar::vfunction18()
{
	return 0x1d;
}

// FUNCTION: STARFLEETOP 0x00411999
// FUNCTION: STARFLEETOP 0x004119b5
tEntity_Astral_Pulsar::~tEntity_Astral_Pulsar()
{
	if (field_0x1bc)
	{
		field_0x1bc->vfunction10();
		field_0x1bc = 0;
	}
}
