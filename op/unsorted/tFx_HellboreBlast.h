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
	virtual void vfunction2(void *a);

	// HYPOTHESIS: a member of this class (it lies between the class's other functions).
	void fn_004f798e(tView3D *view, float angle, float t);
	// HYPOTHESIS: a member too (it pops its own arguments and never reads this).
	void fn_004f7b83(tView3D *view, float t, tPoint3 position, float size);

	float	field_20;	// HYPOTHESIS: how long the blast lasts (slot 2 divides the elapsed time by it)
	float	field_24;	// HYPOTHESIS: the start time (slot 2 subtracts it from the global at 0x0092f61c)
	tPoint3	field_28;	// HYPOTHESIS: the place the blast was fired from
	tPoint3	field_34;	// HYPOTHESIS: the blast's centre (the ring's matrices are moved to it)
	char	pad_40[0x44 - 0x40];
	float	field_44;	// HYPOTHESIS: the blast's radius
	tPoint3	field_48;	// HYPOTHESIS: a point on the target (slot 2 passes it to the target's slot 29)
	long	field_54;	// the target's entity ID
	char	pad_58[0x2c8 - 0x58];
	bool	field_2c8;	// HYPOTHESIS: the type (slot 2 draws nothing while it is clear)
};

#endif	// tFx_HellboreBlast_h
