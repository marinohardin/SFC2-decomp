//	tEntityWayPntMarker.h: tEntityWayPntMarker, the way point marker entity.
// Evidence:  RTTI (base tPhysicalEntity), vftable 0x00795e68; original file unknown.

#ifndef tEntityWayPntMarker_h
#define tEntityWayPntMarker_h 1

#include "Source/entity/entity_physical.h"

// 0x1bc bytes, as tPhysicalEntity: 0x004232ff news 0x1bc for it, so the class adds no member.
// Its vftable overrides tPhysicalEntity's in slots 3, 4 and 17, and fills the three pure slots
// 62, 64 and 65 with bodies the linker folded with other classes' (0x00504078, 0x0041c23c).
class tEntityWayPntMarker : public tPhysicalEntity
{
public:
	// body at 0x00410a4d
	tEntityWayPntMarker();
	// body at 0x00410b19 (sets the vftable, then tPhysicalEntity's); deleting 0x00410ada.
	virtual ~tEntityWayPntMarker();
	// slot 3 (0x00410af6): calls tPhysicalEntity's only when the entity at +0x18 passes
	// 0x004235f0.
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	// slot 4 (0x00410b24)
	virtual void vfunction5();
	// slot 17 (0x0043fa4a): returns 4.
	virtual int vfunction18();
	// slots 62 and 64: 0x00504078, a body shared with the weapons' default (loads a constant).
	virtual float vfunction63();
	virtual float vfunction65();
	// slot 65: 0x0041c23c (xor ax, ax), folded with tEntity_Weapon::vfunction66.
	virtual short vfunction66(char aValue);
};

typedef char tEntityWayPntMarker_size_is_0x1bc[ sizeof( tEntityWayPntMarker ) == 0x1bc ? 1 : -1 ];

#endif	// tEntityWayPntMarker_h
