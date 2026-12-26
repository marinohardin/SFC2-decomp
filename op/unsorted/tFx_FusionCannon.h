//	tFx_FusionCannon.h: tFx_FusionCannon, a fusion cannon's effect.
// Evidence:  class (RTTI name; original file unknown)

#ifndef tFx_FusionCannon_h
#define tFx_FusionCannon_h 1

#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base, vftable 0x007aa33c. Size 0x44 (RTTI's estimate). Member names are offsets.
// HYPOTHESIS: the third argument of slot 12 is the float the base declares; this override stores
// it whole.
class tFx_FusionCannon : public tFx_Base
{
public:
	tFx_FusionCannon(float a);	// 0x004f46b4
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a);

	float	field_20;	// HYPOTHESIS: a start time (the constructor copies the float at 0x0092f61c)
	tPoint3	field_24;
	tPoint3	field_30;
	float	field_3c;
	float	field_40;	// HYPOTHESIS: the type (the constructor stores its argument)
};

typedef char tFx_FusionCannon_size_is_0x44[sizeof(tFx_FusionCannon) == 0x44 ? 1 : -1];

#endif	// tFx_FusionCannon_h
