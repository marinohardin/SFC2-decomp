//	tFx_Organian.h: tFx_Organian, the effect an Organian astral entity keeps.
// Evidence:  class (RTTI; original file unknown)

#ifndef tFx_Organian_h
#define tFx_Organian_h 1

#include "unsorted/tFx_Base.h"

// RTTI gives tFx_Base as the only base. The constructor 0x004ffaf3 zeroes the four floats at
// +0x20 to +0x2c; the vftable 0x007aa834 replaces slots 2 and 14. Size 0x30 (RTTI's estimate).
class tFx_Organian : public tFx_Base
{
public:
	tFx_Organian();
	virtual void vfunction2(void *a);
	virtual float vfunction14();

	float	field_20;
	float	field_24;
	float	field_28;
	float	field_2c;
};

typedef char tFx_Organian_size_is_0x30[sizeof(tFx_Organian) == 0x30 ? 1 : -1];

#endif	// tFx_Organian_h
