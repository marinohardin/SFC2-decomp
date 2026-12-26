//	tFx_ESG.h: tFx_ESG, the effect of an ESG.
// Evidence:  class (RTTI name; original file unknown)

#ifndef tFx_ESG_h
#define tFx_ESG_h 1

#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base, vftable 0x007aa128 (slot 2 0x004f0f3d and slot 12 0x004f09d3 are this
// class's). Size 0x38 (RTTI's estimate). Member names are offsets; only the members this unit's
// function uses are declared. HYPOTHESIS: the third argument of slot 12 is the float the base
// declares; this override stores it whole.
class tFx_ESG : public tFx_Base
{
public:
	tFx_ESG(float a, int b);
	virtual void vfunction2(void *a);    // 0x004f0f3d, vftable 0x007aa128, slot 2
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	float	field_20;
	tPoint3	field_24;
	float	field_30;
	float	field_34;
};

typedef char tFx_ESG_size_is_0x38[sizeof(tFx_ESG) == 0x38 ? 1 : -1];

#endif	// tFx_ESG_h
