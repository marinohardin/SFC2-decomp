//	tFx_HellboreBlast.h: tFx_HellboreBlast, the effect of a hellbore's blast.
// Evidence:  class (RTTI: base tFx_Base; original file unknown)

#ifndef tFx_HellboreBlast_h
#define tFx_HellboreBlast_h 1

#include "unsorted/tFx_Base.h"

class tView3D;

// Only the members a matched function needs are declared; the overrides and the size are not
// known yet.
class tFx_HellboreBlast : public tFx_Base
{
public:
	// HYPOTHESIS: a member of this class (it lies between the class's other functions).
	void fn_004f798e(tView3D *view, float angle, float t);
	// HYPOTHESIS: a member too (it pops its own arguments and never reads this).
	void fn_004f7b83(tView3D *view, float t, tPoint3 position, float size);

	char	pad_20[0x34 - 0x20];
	tPoint3	field_34;	// HYPOTHESIS: the blast's centre (the ring's matrices are moved to it)
	char	pad_40[0x44 - 0x40];
	float	field_44;	// HYPOTHESIS: the blast's radius
};

#endif	// tFx_HellboreBlast_h
