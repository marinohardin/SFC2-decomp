//	tEntity_ProximityDetonation.h: tEntity_ProximityDetonation, a proximity detonation entity.
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntity_ProximityDetonation_h
#define tEntity_ProximityDetonation_h 1

#include "unsorted/tEntity.h"

class tFx_Base;

// HYPOTHESIS: the base is tEntity, or a class between them; only the members this unit's matched
// functions need are declared.
class tEntity_ProximityDetonation : public tEntity
{
public:
	tEntity_ProximityDetonation();
	virtual ~tEntity_ProximityDetonation();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int

	// HYPOTHESIS: the members are laid out as tEntity_Shockwave's.
	double	field_0x88;
	tFx_Base	*field_0x90;
	float	field_0x94;
};

#endif	// tEntity_ProximityDetonation_h
