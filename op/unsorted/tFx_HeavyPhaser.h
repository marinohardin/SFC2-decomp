//	tFx_HeavyPhaser.h: tFx_HeavyPhaser, the effect of a heavy phaser.
// Evidence:  class (RTTI name; original file unknown)

#ifndef tFx_HeavyPhaser_h
#define tFx_HeavyPhaser_h 1

#include "unsorted/tFx_Base.h"

class tView3D;

// RTTI: base tFx_Base. HYPOTHESIS: only the members the bytes need are declared.
class tFx_HeavyPhaser : public tFx_Base
{
public:
	tFx_HeavyPhaser(const tPoint3 &p, const tPoint3 &p2);
	virtual void vfunction2(void *a);
	void fn_004f5568(tView3D *view);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	tPoint3	field_3c;
	tPoint3	field_48;
};

#endif	// tFx_HeavyPhaser_h
