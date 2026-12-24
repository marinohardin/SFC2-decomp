// Unit:      unsorted/tFx_Phaser.cpp
// Functions: 0x004ffe06 to 0x00500312, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Phaser.h"
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x004ffe06
tFx_Phaser::tFx_Phaser( tBmpSurf *bmp )
{
	field_40 = *(tPoint3 *)bmp;
	field_38 = 0.0f;
	field_3c = 1.0f;
}

// HYPOTHESIS: argument and return types; one dword is passed through, and both functions
// pop it themselves.
void __stdcall fn_004ffe39( void *arg );

// FUNCTION: STARFLEETOP 0x00500306
void __stdcall fn_00500306( void *arg )
{
	fn_004ffe39( arg );
}

// FUNCTION: STARFLEETOP 0x00500312
void tFx_Phaser::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		// MATCH-ONLY: the original loads this into ecx for the call to 0x00500306, which ignores it.
		union { void (__stdcall *plain)(void *); void (tFx_Phaser::*member)(void *); } draw;
		draw.plain = fn_00500306;
		(this->*draw.member)(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
