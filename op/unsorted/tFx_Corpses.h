//	tFx_Corpses.h: tFx_Corpses, the effect a corpses entity keeps.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007a98cc; original file unknown)

#ifndef tFx_Corpses_h
#define tFx_Corpses_h 1

#include "unsorted/tFx_Base.h"

// The constructor is 0x004ed8b7. The vftable overrides slots 1, 11 and 13 (0x004ed999,
// 0x004f3c55, 0x004ed970); slot 0 is the deleting destructor the effects without a destructor
// of their own share (0x004ed97d). Slot 11 stores its first point at +0x20 and its value at
// +0x2c; tFx_ProximityDetonation, tFx_Pulsar, tFx_Shockwave, tFx_Shockwave2 and
// tFx_DisruptorMuzzleFlash share that body. tEntity_Corpses passes the entity's position twice
// and 1.0 (0x004120ea).
class tFx_Corpses : public tFx_Base
{
public:
	tFx_Corpses();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &aPoint1, const tPoint3 &aPoint2, float aValue);
	virtual float vfunction14();

	tPoint3	field_20;
	float	field_2c;
	tPoint3	field_30[60];	// the constructor (0x004ed8b7) fills 60 points from +0x30
};

// HYPOTHESIS: 0x300 bytes, the 60 points the constructor fills; its allocation is not read yet.
typedef char tFx_Corpses_size_is_0x300[sizeof(tFx_Corpses) == 0x300 ? 1 : -1];

#endif	// tFx_Corpses_h
