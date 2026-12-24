//	tFx_Tractor.h: tFx_Tractor, the tractor beam's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aac38; original file unknown)

#ifndef tFx_Tractor_h
#define tFx_Tractor_h 1

#include "unsorted/tFx_Base.h"

// 0x40 bytes (0x0050786e allocates that much). The constructor 0x00507020 calls tFx_Base's, sets
// the vftable and clears the members after the global at 0x0092f61c it copies to +0x20. Slot 12
// (0x00507066) stores its two points at +0x24 and +0x30 and its value at +0x3c, then sets the
// base's field_10 to half their distance and field_14 to their midpoint. Slot 2 (0x005070fe)
// draws it. tEntity_Tractor's slot 3 calls slots 12 and 13 of the effect it keeps.
class tFx_Tractor : public tFx_Base
{
public:
	tFx_Tractor();
	virtual ~tFx_Tractor();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	float	field_20;	// HYPOTHESIS: the meaning (the constructor copies the float at 0x0092f61c)
	tPoint3	field_24;
	tPoint3	field_30;
	float	field_3c;
};

typedef char tFx_Tractor_size_is_0x40[sizeof(tFx_Tractor) == 0x40 ? 1 : -1];

#endif	// tFx_Tractor_h
