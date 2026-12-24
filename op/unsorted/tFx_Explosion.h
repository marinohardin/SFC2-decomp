//	tFx_Explosion.h: the explosion effect.

#ifndef tFx_Explosion_h
#define tFx_Explosion_h

#include "unsorted/tFx_Base.h"

class tView3D;
// RTTI: base tFx_Base, vftable 0x007aa218. Size 0x30 (RTTI's estimate). Member names are offsets.
// HYPOTHESIS: the third argument of slot 12 is the float the base declares; this override stores
// it whole.
class tFx_Explosion : public tFx_Base
{
public:
	tFx_Explosion();	// 0x004f29e1
	virtual void vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a);
	virtual void vfunction2(void *a);
	void fn_004f2a4a(tView3D *view);	// HYPOTHESIS: the class (it reads +0x20 as a point and +0x2c as a float)
	tPoint3	field_20;
	float	field_2c;
};

typedef char tFx_Explosion_size_is_0x30[sizeof(tFx_Explosion) == 0x30 ? 1 : -1];

#endif
