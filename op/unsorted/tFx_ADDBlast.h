//	tFx_ADDBlast.h: tFx_ADDBlast, the effect an ADD blast entity keeps.
// Evidence:  class (RTTI: base tFx_Base; original file unknown)

#ifndef tFx_ADDBlast_h
#define tFx_ADDBlast_h 1

#include "unsorted/tFx_Base.h"

// The constructor 0x004ec34f calls tFx_Base's constructor and sets the vftable 0x007a97c0, whose
// slots 2, 12 and 13 are this class's own (0x004ec5f0, 0x004ec3ed, 0x004ec5c3); its one
// allocation (0x004ecc8c) is 0x78 bytes. The constructor stores its argument at +0x20, a global
// at +0x24 and zeroes the four points from +0x28 and the value at +0x64; slot 12 sets the points
// from +0x28 to +0x4c and the value at +0x64, and the point at +0x58 from its first argument.
// Unclaimed; the constructor calls it with no argument.
void fn_004ec2a9();

class tView3D;

class tFx_ADDBlast : public tFx_Base
{
public:
	tFx_ADDBlast(float a);
	virtual ~tFx_ADDBlast();
	virtual void vfunction2(void *a);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);
	virtual void vfunction13();
	// Slot 2 calls both with this in ecx; the first ignores it.
	void fn_004ec752(tPoint3 aPos, float aTime, tView3D *view);
	void fn_004ec922(tPoint3 aPos, float aTime, tView3D *view);	// HYPOTHESIS: the return type (slot 2 ignores it)

	float	field_20;	// the constructor's argument; slot 2 caps the effect's age with it
	float	field_24;	// HYPOTHESIS: the meaning (the constructor copies the float at 0x0092f61c)
	tPoint3	field_28;
	tPoint3	field_34;
	tPoint3	field_40;
	tPoint3	field_4c;
	tPoint3	field_58;
	float	field_64;	// HYPOTHESIS: the type (slot 12's third argument)
	float	field_68[4];	// the time slot 2 passes for each of the four points from +0x28
};

typedef char tFx_ADDBlast_size_is_0x78[sizeof(tFx_ADDBlast) == 0x78 ? 1 : -1];

#endif	// tFx_ADDBlast_h
