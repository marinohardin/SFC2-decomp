//	tFx_Explosion_Debris.h: tFx_Explosion_Debris, the debris of an explosion.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#ifndef tFx_Explosion_Debris_h
#define tFx_Explosion_Debris_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_004f324a_Object.h"

// HYPOTHESIS: derives from the RTTI base tFx_Base (the members at +0x14 and the slots called are its).
class tFx_Explosion_Debris : public tFx_Base
{
public:
	virtual void vfunction2(void *a);

	void fn_004f2d97(const tPoint3 &pos, long param_2, float param_3);
	// HYPOTHESIS: a member of this class (the symbol table gives it none): it sets these members.
	void fn_004f2e07(long param_1, short param_2, long param_3);
	void fn_004f30f3();
	// HYPOTHESIS: a member of this class (the symbol table gives it none): it is called on this.
	void fn_004f2e60(tView3D *view);

	tPoint3 mPos;		// HYPOTHESIS: where the explosion is
	float field_2c;
	long field_30;
	long mCount;		// HYPOTHESIS: number of debris pieces
	long field_38;
	fn_004f324a_Object mDebris[1];	// HYPOTHESIS: the pieces; the array's length is not known
};

#endif	// tFx_Explosion_Debris_h
