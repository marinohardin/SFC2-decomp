//	tEntity_Placeholder.h: tEntity_Placeholder, a physical entity that holds a place.
// Evidence:  class (RTTI: base tPhysicalEntity, vftable 0x00796d74; original file unknown)

#ifndef tEntity_Placeholder_h
#define tEntity_Placeholder_h 1

#include "Source/entity/entity_physical.h"

// 0x1c8 bytes (0x0041455b's operator new argument). The constructor 0x0041424a takes
// the ship that explodes and its model. HYPOTHESIS: both pointers are declared as int, as
// 0x0041455b passes them on. The vftable overrides slots 0, 2, 4, 17, 62, 64 and 65
// (0x004144f7, 0x0041451e, 0x00414552, 0x00414557, 0x00504078 twice, 0x0041c23c): slot 4 clears
// fIsAlive, slot 2 calls it once a float of the object is more than 4 seconds behind the clock
// global at 0x00c7c150, slots 62 and 64 are the default the weapons share, slot 65 returns 0.
class tEntity_Placeholder : public tPhysicalEntity
{
public:
	tEntity_Placeholder(int a, int b);
	virtual ~tEntity_Placeholder();
	virtual void vfunction3();
	virtual void vfunction5();
	virtual int vfunction18();
	virtual float vfunction63();
	virtual float vfunction65();
	virtual short vfunction66(char aValue);

	// The ship's fID and fTeam.
	tID	field_0x1bc;
	tID	field_0x1c0;
	// Slot 2 (0x0041451e) loads it with a 4-byte fld and subtracts it from the clock.
	float	field_0x1c4;
};

typedef char tEntity_Placeholder_size_is_0x1c8[sizeof(tEntity_Placeholder) == 0x1c8 ? 1 : -1];

#endif	// tEntity_Placeholder_h
