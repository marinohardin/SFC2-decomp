// Unit:      unsorted/fn_004BAEF4.cpp
// Functions: 0x004baef4 to 0x004baf7a, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"
#include "unsorted/tNetMsg_kSetGameSpeed.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tScrollText_Base.h"
#include "Tiger/tstringtag.h"

extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
extern int gValue_0090b670;
extern int g_0090bf08;	// HYPOTHESIS: the game speed setting, 1 to 11 (g_0090bed8's member at +0x30)
extern const unsigned char g_007a1738[4];	// HYPOTHESIS: the text's colour

// HYPOTHESIS: a global tMatrix at 0x0091a040; its name is not known.
// FUNCTION: STARFLEETOP 0x004baed1
// FUNCTION: STARFLEETOP 0x004baee2
tMatrix g_0091a040;

// fn_0045d3ad_Object_m34 is in unsorted/fn_0045d3ad_Object.h; empty lines keep the line numbers.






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

// HYPOTHESIS: steps the game speed: a positive argument lowers it, any other raises it. In
// network state 8 it also shows the new speed and sends it to the other players.
// FUNCTION: STARFLEETOP 0x004baf7a
void tState_Tactical::fn_004baf7a(int direction)
{
	int state = gNetControl.fn_004326a4();
	if (gNetControl.fn_004317bd() && state == 8)
	{
		if (gValue_0090b670 != 2)
		{
			tNetMsg_kSetGameSpeed msg;
			int step = g_0090bf08;
			char sign;
			if (direction > 0)
			{
				msg.fSpeed = step - 1;
				sign = '-';
			}
			else
			{
				msg.fSpeed = step + 1;
				sign = '+';
			}
			if (msg.fSpeed > 11.0f)
				msg.fSpeed = 11.0f;
			else if (msg.fSpeed < 1.0f)
				msg.fSpeed = 1.0f;
			else
			{
				tString text("");
				tString value("");
				tStringGroupTag *tags = new tStringGroupTag("HUDText");
				if (tags)
				{
					text = tags->mGetString(2);
					delete tags;
				}
				text = text + sign + "1: ";
				tags = new tStringGroupTag("HUDText");
				if (tags)
				{
					value = tags->mGetString(3);
					delete tags;
				}
				tString number;
				number.mAppendInt32s((long)msg.fSpeed, 1);
				value = value + number;
				text = text + value;
				g_0096908c->vfunction8(text.mWideStr(), (long)g_007a1738);
			}
			int mode = gObject_0090b730.fn_0060ca4f();
			if (mode != 5 && mode != 2 && !gObject_0092deb4->vfunction57())
			{
				gNetControl.mQueueMsg(&msg, 0x1f, -1, 0.0);
				fn_005d80e0();
			}
		}
		else
		{
			fn_0045d3ad_Object *object = (fn_0045d3ad_Object *)&g_0090bed8;
			if (direction > 0)
				object->fn_0045d3fd(fn_0045d3ad_Object_m34(object) - 0.1f);
			else
				object->fn_0045d3fd(fn_0045d3ad_Object_m34(object) + 0.1f);
			return;
		}
	}
	if (!gObject_0092deb4->vfunction57())
	{
		int mode = gObject_0090b730.fn_0060ca4f();
		if (mode != 5 && mode != 2)
		{
			float speed = g_0090bf08;
			if (direction > 0)
				speed -= 1.0f;
			else
				speed += 1.0f;
			if (speed > 11.0f)
				speed = 11.0f;
			else if (speed < 1.0f)
				speed = 1.0f;
			((fn_0045d3ad_Object *)&g_0090bed8)->fn_0045d432((long)speed);
			fn_005d80e0();
		}
	}
}

}
