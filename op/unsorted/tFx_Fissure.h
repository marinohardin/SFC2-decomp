//	tFx_Fissure.h: tFx_Fissure, a space-rift effect.
// Evidence:  class (RTTI; original file unknown)

#ifndef tFx_Fissure_h
#define tFx_Fissure_h 1

#include "unsorted/tFx_Base.h"

// RTTI gives tFx_Base as the only base. The constructor 0x004f3c0d zeroes the point and the float at
// +0x20 to +0x2c; the vftable 0x007aa2e0 replaces slots 2 and 14. Size 0x30 (RTTI's estimate).
class tFx_Fissure : public tFx_Base
{
public:
	tFx_Fissure();
	virtual void vfunction2(void *a);
	virtual float vfunction14();

	tPoint3	field_20;	// HYPOTHESIS: the type (the constructor zeroes it through mSet)
	float	field_2c;
};

typedef char tFx_Fissure_size_is_0x30[sizeof(tFx_Fissure) == 0x30 ? 1 : -1];

#endif	// tFx_Fissure_h
