//	tFx_Shockwave2.h: tFx_Shockwave2, a second shockwave effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aabe0; original file unknown)

#ifndef tFx_Shockwave2_h
#define tFx_Shockwave2_h 1

#include "unsorted/tFx_Base.h"

// 0x30 bytes (the factory 0x00506f07 allocates that much); the constructor is 0x005067ee. The
// vftable overrides slot 1 (0x00506e94) and shares slot 11 with tFx_Corpses (0x004f3c55: the
// point at +0x20, the value at +0x2c); slot 0 is the deleting destructor the effects without a
// destructor of their own share (0x004ed97d).
class tFx_Shockwave2 : public tFx_Base
{
public:
	tFx_Shockwave2();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	void fn_00506836(class tView3D *view);	// HYPOTHESIS: the return type (slot 1 ignores it)

	tPoint3	field_20;
	float	field_2c;
};

typedef char tFx_Shockwave2_size_is_0x30[sizeof(tFx_Shockwave2) == 0x30 ? 1 : -1];

#endif	// tFx_Shockwave2_h
