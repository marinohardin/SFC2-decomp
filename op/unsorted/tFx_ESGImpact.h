//	tFx_ESGImpact.h: tFx_ESGImpact, the effect of an ESG field's impact.
// Evidence:  class (RTTI name; original file unknown)

#ifndef tFx_ESGImpact_h
#define tFx_ESGImpact_h 1

#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base. Member names are offsets; the layout is what these functions read and write.
class tFx_ESGImpact : public tFx_Base
{
public:
	tFx_ESGImpact(float a);	// 0x004f1d61
	virtual void vfunction2(void *a);	// 0x004f1e81
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	float	field_3c;
	tPoint3	field_40;
};

typedef char tFx_ESGImpact_size_is_0x4c[sizeof(tFx_ESGImpact) == 0x4c ? 1 : -1];

#endif	// tFx_ESGImpact_h
