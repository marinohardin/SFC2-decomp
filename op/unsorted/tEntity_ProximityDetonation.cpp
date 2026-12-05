//	tEntity_ProximityDetonation.cpp: tEntity_ProximityDetonation, a proximity detonation entity.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ProximityDetonation : public tEntity
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
};

// FUNCTION: STARFLEETOP 0x00420c3a
int tEntity_ProximityDetonation::vfunction18()
{
	return 6;
}
