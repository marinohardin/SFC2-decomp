//	tEntity_Astral_Pulsar.cpp: tEntity_Astral_Pulsar, an astral entity.

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: like tEntity_Astral_Organian, the original probably derives this class from
// tEntity_Astral; that class is declared only inside unsorted/fn_00411790.cpp, so until it has
// a header the base here is tPhysicalEntity.
class tEntity_Astral_Pulsar : public tPhysicalEntity
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
};

// FUNCTION: STARFLEETOP 0x00411995
int tEntity_Astral_Pulsar::vfunction18()
{
	return 0x1d;
}
