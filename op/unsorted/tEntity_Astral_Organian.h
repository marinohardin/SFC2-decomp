//	tEntity_Astral_Organian.h: tEntity_Astral_Organian, an astral entity.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x00796534; original file unknown)

#ifndef tEntity_Astral_Organian_h
#define tEntity_Astral_Organian_h 1

#include "unsorted/tEntity_Astral.h"
#include "unsorted/tFx_Organian.h"

class tEntity_Astral_Organian : public tEntity_Astral
{
public:
	tEntity_Astral_Organian();
	virtual ~tEntity_Astral_Organian();
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
	virtual void vfunction67(tEntity_Astral *aOther);	// slot 66: 0x005d0311, a shared empty body
	// Slot 67: 0x00411790, folded with tPhysicalEntity::vfunction41; copies the name to +0x11c.
	virtual void vfunction68(const char *aName);

	tFx_Organian *field_0x1bc;
};

#endif	// tEntity_Astral_Organian_h
