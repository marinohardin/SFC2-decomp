// Unit:      unsorted/tFx_Explosion_Debris.cpp
// Functions: 0x004f2d97 to 0x004f30f3, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tApp3dBase.h"

// HYPOTHESIS: one piece of debris, 0x44 bytes; the exe gives its class no name.
class fn_004f324a_Object
{
public:
	void fn_004f3232(const tPoint3 &pos, long param_2, float param_3);
	void fn_004f324a();
	void fn_004f32a0(tView3D *view);

	char pad_00[0x40];
	short field_40;		// HYPOTHESIS: a 16-bit value every piece is given
	char pad_42[0x2];
};

extern float g_007aa26c;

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

// FUNCTION: STARFLEETOP 0x004f2d97
void tFx_Explosion_Debris::fn_004f2d97(const tPoint3 &pos, long param_2, float param_3)
{
	vfunction5();
	mPos = pos;
	field_2c = param_3;
	field_14 = mPos;
	if (mCount)
	{
		for (long i = 0; i < mCount; i++)
			mDebris[i].fn_004f3232(pos, param_2, param_3);
	}
}

// FUNCTION: STARFLEETOP 0x004f2e07
void tFx_Explosion_Debris::fn_004f2e07(long param_1, short param_2, long param_3)
{
	field_30 = param_1;
	field_38 = param_3;
	if (param_1 > 4)
	{
		mCount = (long) (param_1 * g_007aa26c);
		if (mCount > 20)
			mCount = 20;
	}
	else
		mCount = 0;
	mCount = 10;
	for (long i = 0; i < mCount; i++)
		mDebris[i].field_40 = param_2;
}

// FUNCTION: STARFLEETOP 0x004f3066
void tFx_Explosion_Debris::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f2e60(view);
		for (long i = 0; i < mCount; i++)
			mDebris[i].fn_004f32a0(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}

// FUNCTION: STARFLEETOP 0x004f30f3
void tFx_Explosion_Debris::fn_004f30f3()
{
	for (long i = 0; i < mCount; i++)
		mDebris[i].fn_004f324a();
}
