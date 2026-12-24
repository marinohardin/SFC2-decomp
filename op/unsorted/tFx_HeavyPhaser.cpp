// Unit:      unsorted/tFx_HeavyPhaser.cpp
// Functions: 0x004f5525 to 0x004f5baa, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"
#include "unsorted/tApp3dBase.h"

// RTTI: base tFx_Base. HYPOTHESIS: only the members the bytes need are declared.
class tFx_HeavyPhaser : public tFx_Base
{
public:
	tFx_HeavyPhaser(const tPoint3 &p, const tPoint3 &p2);
	virtual void vfunction2(void *a);
	void fn_004f5568(tView3D *view);

	char	field_20[0x38 - 0x20];
	float	field_38;
	tPoint3	field_3c;
	tPoint3	field_48;
};

// FUNCTION: STARFLEETOP 0x004f5525
tFx_HeavyPhaser::tFx_HeavyPhaser(const tPoint3 &p, const tPoint3 &p2)
{
	field_3c = p;
	field_48 = p2;
	field_38 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004f5baa
void tFx_HeavyPhaser::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f5568(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
