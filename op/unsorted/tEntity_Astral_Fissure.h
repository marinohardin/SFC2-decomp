//	tEntity_Astral_Fissure.h: tEntity_Astral_Fissure, an astral entity.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x00796420; original file unknown)

#ifndef tEntity_Astral_Fissure_h
#define tEntity_Astral_Fissure_h 1

#include "unsorted/tEntity_Astral.h"

// The vftable (68 slots) overrides slots 0, 13 and 17 (0x004117ed, 0x0041185c, 0x004117e9) and
// shares slots 2, 24 and 25 with the other astral entities; slot 66 is a shared empty body
// (0x005d0311). Its size is not read anywhere yet: only the member the constructor
// sets is known.
class tEntity_Astral_Fissure : public tEntity_Astral
{
public:
	tEntity_Astral_Fissure();
	virtual ~tEntity_Astral_Fissure();
	virtual float vfunction14();
	virtual int vfunction18();
	virtual void vfunction67(tEntity_Astral *aOther);
	// Slot 67: 0x00411790, folded with tPhysicalEntity::vfunction41; copies the name to +0x11c.
	virtual void vfunction68(const char *aName);

	int field_0x1bc;
};

#endif	// tEntity_Astral_Fissure_h
