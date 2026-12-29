//	tEntity_Astral_WormHole.cpp: tEntity_Astral_WormHole, an astral entity.

#define tvectormath_all_members	// mRotYRadians
#define tObject_00413a8d_arg_vfunction27_flags
// The class is in unsorted/tEntity_Astral_WormHole.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_WormHole.h"
#include "unsorted/tEntity_Astral_Hypermass.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock

tObject_00413a8d_arg *fn_0042f39a(const char *aName);

// FUNCTION: STARFLEETOP 0x004115ef
tEntity_Astral_WormHole::tEntity_Astral_WormHole()
{
	field_0x1bc = 0;
	fProperties |= 3;
	fn_00413a8d(fn_0042f39a("assets/models/Wormhole/Wormhole.mod"));
}

// FUNCTION: STARFLEETOP 0x0041163c
int tEntity_Astral_WormHole::vfunction18()
{
	return 0x1a;
}

// FUNCTION: STARFLEETOP 0x00411640
// FUNCTION: STARFLEETOP 0x0041165c
tEntity_Astral_WormHole::~tEntity_Astral_WormHole()
{
	// HYPOTHESIS: field_0x1bc is the effect created in the constructor, as in the Fissure.
	if (field_0x1bc)
	{
		((tFx_Base *)field_0x1bc)->vfunction10();
		field_0x1bc = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004116af
void tEntity_Astral_Hypermass::vfunction3()
{
	// HYPOTHESIS: field_0x1bc is the effect created in the constructor, as in the Fissure.
	if (field_0x1bc)
		((tFx_Base *)field_0x1bc)->vfunction12(fCurrPos, fCurrPos, 1.0f);
}

// Draws the worm hole's model turning about its Y axis, one turn every five units of the clock.
// FUNCTION: STARFLEETOP 0x004116cc
void tEntity_Astral_WormHole::vfunction4(tObject_00413ac3_arg *aObject)
{
	if (field_0x88 && (fProperties & 1))
	{
		float time = g_0092f61c * 0.2f;
		tMatrix matrix = *fn_00413b34(false);
		matrix.mRotYRadians((time - (int)time) * kPi * 2.0);
		matrix.mPostTranslate(0.0f, 0.0f, -10.0f);
		aObject->vfunction57(&matrix);
		tObject_00413a8d_arg *visual = field_0x88;
		visual->vfunction27(visual->vfunction28(0) | 7);
		visual->vfunction6(aObject, 1.0f, 0);
	}
}

// FUNCTION: STARFLEETOP 0x00411929
void tEntity_Astral_WormHole::vfunction25(tID aID)
{
	g_008e1060.fn_00424a24(g_008e1060.mFindID(aID));
}

// FUNCTION: STARFLEETOP 0x00411a08
void tEntity_Astral_Hypermass::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
}
