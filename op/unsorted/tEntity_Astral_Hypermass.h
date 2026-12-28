//	tEntity_Astral_Hypermass.h: tEntity_Astral_Hypermass, an astral entity.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x007961e4; original file unknown)

#ifndef tEntity_Astral_Hypermass_h
#define tEntity_Astral_Hypermass_h 1

#include "unsorted/tEntity_Astral.h"
#include "unsorted/tFx_Base.h"

// HYPOTHESIS: only the members matched code needs are declared; the later slots and the
// members after field_0x1bc are not yet declared.
class tEntity_Astral_Hypermass : public tEntity_Astral
{
public:
	tEntity_Astral_Hypermass();
	virtual ~tEntity_Astral_Hypermass();
	virtual void vfunction3();
	virtual int vfunction18();
	virtual void vfunction25(tID aID);
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);
	virtual void vfunction67(tEntity_Astral *aOther);	// slot 66: 0x00411497
	// Slot 67: 0x00411790, folded with tPhysicalEntity::vfunction41; copies the name to +0x11c.
	virtual void vfunction68(const char *aName);

	int field_0x1bc;
};

#endif	// tEntity_Astral_Hypermass_h
