// Unit:      unsorted/fn_004BAEF4.cpp
// Functions: 0x004baef4 to 0x004baf7a, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"

extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern tEntityMgr g_008e1060;

namespace tState_Namespace_Tactical
{

// HYPOTHESIS: sends the controlled ship a new speed, at most once every tenth of a second.
// FUNCTION: STARFLEETOP 0x004baef4
void tState_Tactical::fn_004baef4(float speed)
{
	if (gNetControl.fn_004317bd())
	{
		tNetMsg_kAdjustSpeed msg;
		double now = g_00c7c150;
		if (field_490 < now)
		{
			field_490 = g_00c7c150 + 0.1f;
			tID id = ((tObject_00525081 *)&g_008e1060)->fn_00525081();
			if (g_008e1060.fn_0042496f(id))
			{
				msg.field_0x4 = speed;
				gNetControl.mQueueMsg(&msg, 2, id, 250.0);
			}
		}
	}
}

}
