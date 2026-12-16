//	tFx_TRBeam.h: tFx_TRBeam, a beam's effect.
// Evidence:  class (RTTI: base tFx_Base, vftable 0x007aacf8; original file unknown)

#ifndef tFx_TRBeam_h
#define tFx_TRBeam_h 1

#include "unsorted/tFx_Base.h"

// The constructor 0x00508115 calls tFx_Base's and sets +0x38 to 0 and +0x3c to 1.0, as
// tFx_Phaser's does. The vftable overrides slot 1 (0x0050878d) and shares slot 11 with
// tFx_ESGLance (0x00508131: the points at +0x20 and +0x2c and the value at +0x38). Its slot 0,
// 0x004ed97d, only calls tFx_Base's destructor and frees the object: many effects share it.
class tFx_TRBeam : public tFx_Base
{
public:
	tFx_TRBeam();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	void fn_0050816e(class tView3D *view);	// HYPOTHESIS: the return type (slot 1 ignores it)

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	float	field_3c;	char	pad_40[0xc];	// the factory 0x005087f6 allocates 0x4c
};

// HYPOTHESIS: RTTI's estimate (64 bytes), which the last member the constructor sets fills.
typedef char tFx_TRBeam_size_is_0x4c[sizeof(tFx_TRBeam) == 0x4c ? 1 : -1];

#endif	// tFx_TRBeam_h
