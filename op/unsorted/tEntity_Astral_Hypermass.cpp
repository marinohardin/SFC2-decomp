#include "unsorted/tEntity_Astral_Hypermass.h"

// FUNCTION: STARFLEETOP 0x00411424
int tEntity_Astral_Hypermass::vfunction18()
{
	return 0x17;
}

// FUNCTION: STARFLEETOP 0x00411428
// FUNCTION: STARFLEETOP 0x00411444
tEntity_Astral_Hypermass::~tEntity_Astral_Hypermass()
{
	// HYPOTHESIS: as in tEntity_Astral_Fissure, slot 9 marks the effect for removal.
	if (field_0x1bc)
	{
		((tFx_Base *)field_0x1bc)->vfunction10();
		field_0x1bc = 0;
	}
}

#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0040ce21.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
extern float g_0090bee0;	// the frame's time

// The hypermass pulls an entity towards it, harder the nearer it is, and damages it within 10.
// FUNCTION: STARFLEETOP 0x00411497
void tEntity_Astral_Hypermass::vfunction67(tEntity_Astral *aOther)
{
	if (aOther != this)
	{
		static tObject_0040ce21 marker("Willow and Oak you will bend to my will.  I will crush you all!");
		tPoint3 velocity = aOther->vfunction57();
		tPoint3 delta = fCurrPos - aOther->fCurrPos;
		float distance = delta.mLength();
		float pull = 0.0f;
		if (distance != 0.0f)
		{
			if (distance < 20.0f)
			{
				if (distance < 10.0f)
				{
					unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
					tID id = fID;
					aOther->vfunction27(id, g_008e1060.fn_004245e1(aOther, this), 10000, seed, 0xc);
				}
				else
					pull = 320.0f;
			}
			else
				pull = 300.0f / distance * 20.0f;
		}
		delta.mNormalize();
		delta = delta * (g_0090bee0 * pull);
		// HYPOTHESIS: slot 55 takes the point by value; the class declares its three floats.
		// MATCH-ONLY: the call goes through the vtable by hand because of that declaration.
		typedef void (tEntity_Astral::*tSlot55)(tPoint3);
		(aOther->*(*(tSlot55 *)(*(void ***)aOther + 0xdc / 4)))(velocity + delta);
	}
}
