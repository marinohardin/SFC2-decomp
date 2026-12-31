// Unit:      unsorted/tProbeSystem_00439E98.cpp
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tProbeSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00510a85_object.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: a colour (0xffff0000) the scrolling text takes by address.
extern const char g_0079b088[];

// HYPOTHESIS: a global tMatrix at 0x0090b150; its name is not known.
// FUNCTION: STARFLEETOP 0x00439e75
// FUNCTION: STARFLEETOP 0x00439e86
tMatrix g_0090b150;

// FUNCTION: STARFLEETOP 0x00439e98
bool tProbeSystem::fn_00439e98()
{
	if (m_84.m18 > 0 && field_2c->vfunction44() != true)
	{
		if (m_80 == 0)
			return fn_00439ed0();
		return fn_0043a0db();
	}
	return false;
}

// MATCH-ONLY: the casts to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x00439ed0
bool tProbeSystem::fn_00439ed0()
{
	// The original does not use the result.
	field_2c->vfunction108();
	if (m_a0.m18 >= 1.0f)
	{
		tNetMsg_kCreateSeeker msg;
		tEntityShip *ship = (tEntityShip *)field_2c->vfunction108();
		msg.field_04 = ship->vfunction12();
		msg.field_08 = g_008e1060.mGetNextPlayerID();
		msg.field_0d = 0xff;
		msg.field_0e = 0;
		msg.field_10 = 0;
		msg.field_12 = 0;
		msg.field_0c = 0x12;
		gNetControl.mQueueMsg(&msg, 0xb, ship->fID, 0.0);
		m_84 = m_84.m18 - 1;
		tMinMaxFloat *value = &m_a0;
		value->vfunction3(0.0f);
		if (ship && ship->vfunction59() >= 0)
		{
			ship->vfunction61();
			tID id = ship->fID;
			if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
				g_0096908c->vfunction5("WeaselWarning", 4, (long)g_0079b088, 0.25f);
		}
		if (vfunction35())
			g_p0096d5d8->fn_00510a85(0xc);
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00439ff6
float tProbeSystem::vfunction72()
{
	if (m_84.m18 > 0)
	{
		if (m_80 == 0)
		{
			if (fn_b8() < 1.0f)
				return 1.0f;
		}
		else
		{
			if (m_a0.m18 < 1.0f)
				return 2.0f;
		}
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0043a03d
float tProbeSystem::vfunction76(float param_1, float param_2)
{
	if (m_84.m18 > 0)
	{
		if (m_80 == 0)
		{
			if (fn_b8() < 1.0f && 1.0f < param_1)
			{
				tMinMaxFloat* value = &m_a0;
				value->vfunction3(param_2 + value->m18);
				param_1 -= 1.0f;
			}
		}
		else
		{
			if (fn_b8() < 1.0f && 2.0f < param_1)
			{
				tMinMaxFloat* value = &m_a0;
				value->vfunction3(param_2 * 0.5f + value->m18);
				param_1 -= 2.0f;
			}
		}
	}
	return param_1;
}

// FUNCTION: STARFLEETOP 0x0043a0db
bool tProbeSystem::fn_0043a0db()
{
	if (m_a0.m18 >= 1.0f)
	{
		tEntityShip *ship = (tEntityShip *)field_2c->vfunction108();
		tID target = ship->vfunction12();
		tNetMsg_kCreateSeeker msg;
		int relation = gObject_0090be60->fn_00427669((tEntity *)g_008e1060.fn_0042496f(target), ship->fTeam);
		if (relation != 2 && relation != 3 && relation != 1)
		{
			tID shipID = ship->fID;
			float distance = g_008e1060.mGetDistanceFromEntities(shipID, target);
			if (distance <= 60.0f && target >= 0)
			{
				msg.field_04 = target;
				msg.field_08 = g_008e1060.mGetNextPlayerID();
				msg.field_0d = 0xff;
				msg.field_0e = 0;
				msg.field_0c = 0x12;
				if (ship && ship->vfunction59() >= 0)
				{
					ship->vfunction61();
					tID id = ship->fID;
					if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
						g_0096908c->vfunction5("WeaselWarning", 4, (long)g_0079b088, 0.25f);
				}
				if (g_0090be9c->fn_004105b4() * 60.0f >= distance)
					msg.field_10 = 8;
				else
					msg.field_10 = 0;
				msg.field_12 = 9;
				gNetControl.mQueueMsg(&msg, 0xb, ship->fID, 0.0);
				m_84 = m_84.m18 - 1;
				tMinMaxFloat *value = &m_a0;
				value->vfunction3(0.0f);
				if (vfunction35())
					g_p0096d5d8->fn_00510a85(0xc);
				return true;
			}
		}
	}
	return false;
}
