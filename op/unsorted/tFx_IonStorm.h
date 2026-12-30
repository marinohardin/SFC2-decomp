//	tFx_IonStorm.h: tFx_IonStorm, the effect an ion storm entity keeps.
// Evidence:  class (RTTI: base tFx_Base; original file unknown)

#ifndef tFx_IonStorm_h
#define tFx_IonStorm_h 1

#include "unsorted/tFx_Base.h"
#include "unsorted/fn_004fc649_Object.h"

// The vftable 0x007aa65c extends tFx_Base's: slot 12 is 0x004f3c55 (it stores a point at +0x20 and
// a value at +0x2c), slot 14 0x004fc7ff (this class's). Size 0x98 (RTTI's estimate, and the
// allocation in 0x004fcbc6). Member names are offsets; the layout is the constructor's.
class tFx_IonStorm : public tFx_Base
{
public:
	tFx_IonStorm();
	virtual void vfunction2(void *a);
	virtual float vfunction14();

	tPoint3 field_20;
	float field_2c;
	int field_30;	// the storm's number, counted from the first one made
	fn_004fc649_Object field_34[3];
	float m_94;	// the radius
};

typedef char tFx_IonStorm_size_is_0x98[sizeof(tFx_IonStorm) == 0x98 ? 1 : -1];

#endif	// tFx_IonStorm_h
