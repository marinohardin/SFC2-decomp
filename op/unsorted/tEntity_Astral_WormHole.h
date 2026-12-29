//	tEntity_Astral_WormHole.h: tEntity_Astral_WormHole, a worm hole.
// Evidence:  class (RTTI: base tEntity_Astral, vftable 0x00796304; original file unknown)

#ifndef tEntity_Astral_WormHole_h
#define tEntity_Astral_WormHole_h 1

#include "unsorted/tEntity_Astral.h"

// 0x1c0 bytes (RTTI's estimate, 448). The vftable (68 slots)
// overrides slots 0, 3, 17 and 24 (0x00411640, 0x004116cc, 0x0041163c, 0x00411929), shares
// slots 2 and 25 with the other astral entities and slot 66 with tEntity_Astral_Fissure
// (0x005d0311). Only the slots matched code needs are declared.
class tEntity_Astral_WormHole : public tEntity_Astral
{
public:
	tEntity_Astral_WormHole();
	virtual ~tEntity_Astral_WormHole();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	virtual int vfunction18();
	virtual void vfunction25(tID aID);
	virtual void vfunction67(tEntity_Astral *aOther);
	// Slot 67: 0x00411790, folded with tPhysicalEntity::vfunction41; copies the name to +0x11c.
	virtual void vfunction68(const char *aName);

	int field_0x1bc;
};

typedef char tEntity_Astral_WormHole_size_is_0x1c0[sizeof(tEntity_Astral_WormHole) == 0x1c0 ? 1 : -1];

#endif	// tEntity_Astral_WormHole_h
