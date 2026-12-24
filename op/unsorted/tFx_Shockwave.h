//	tFx_Shockwave.h: tFx_Shockwave, a shockwave's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aab8c; original file unknown)

#ifndef tFx_Shockwave_h
#define tFx_Shockwave_h 1

#include "unsorted/tFx_Base.h"

// 0x30 bytes (the factory 0x00505d0a allocates that much). The constructor 0x0050555a calls
// tFx_Base's and clears +0x20 to +0x2c. The vftable overrides slot 1 (0x00505c97) and shares
// slot 11 with tFx_Corpses (0x004f3c55: the point at +0x20, the value at +0x2c); slot 0 is the
// deleting destructor the effects without a destructor of their own share (0x004ed97d).
class tFx_Shockwave : public tFx_Base
{
public:
	tFx_Shockwave();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	void fn_00505580(class tView3D *view);	// HYPOTHESIS: the return type (slot 1 ignores it)

	tPoint3	field_20;
	float	field_2c;
};

typedef char tFx_Shockwave_size_is_0x30[sizeof(tFx_Shockwave) == 0x30 ? 1 : -1];

#endif	// tFx_Shockwave_h
