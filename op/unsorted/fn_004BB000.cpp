#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tWeaponsOfficerSystem.h"

extern tEntityMgr g_008e1060;
extern int gValue_0090b670;

// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x004bb2af
void fn_004bb2af()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction6();
	}
}

// FUNCTION: STARFLEETOP 0x004bb2e3
void fn_004bb2e3()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction7();
	}
}

// FUNCTION: STARFLEETOP 0x004bb317
void fn_004bb317()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction8();
	}
}

// FUNCTION: STARFLEETOP 0x004bb34b
void fn_004bb34b()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction9();
	}
}

// FUNCTION: STARFLEETOP 0x004bb37f
void fn_004bb37f()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction10();
	}
}

// FUNCTION: STARFLEETOP 0x004bb629
void fn_004bb629()
{
	if (gValue_0090b670 != 2)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
		{
			tObject_0043c0f2 *object = ship->field_0xad4->vfunction80();
			object->fn_0043bdb6(0);
		}
	}
}

// Posts the message 0x1002d when the player's ship still has mines.
// HYPOTHESIS: the supply is the weapons officer's count of mines, as in 0x00457026.
// FUNCTION: STARFLEETOP 0x004bb696
void fn_004bb696()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tWeaponsOfficerSystem *weapons = ship->field_ad4->vfunction78();
		if (weapons)
		{
			tValue<long> *supply = &weapons->field_d8;
			if (supply && supply->m18 > 0)
			{
				c_0046aa10_message msg;
				msg.id = 0x1002d;
				fn_0046aa2b(&msg);
				static tObject_0040ce21 marker("Now why didn't Kirk think of this?");
			}
		}
	}
}

// Steps the strength of the player's tractor system: from nothing, or from below the most, to what
// 0x00454fc9 returns; from the most back to nothing.
// FUNCTION: STARFLEETOP 0x004bb719
void fn_004bb719()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		fn_00454fc9_Object *tractor = (fn_00454fc9_Object *)ship->field_ad4->vfunction75();
		if (tractor)
		{
			tValue<float> &value = tractor->fieldE4;
			if (value <= 0.0001f)
				value = (float)tractor->fn_00454fc9();
			else
			{
				float strength = value + 0.0001f;
				if (strength >= tractor->fn_00454fd5())
				{
					value = 0.0f;
					return;
				}
				value = (float)tractor->fn_00454fc9();
			}
			ship->fn_00419e4a(0x1a);
		}
	}
}

// HYPOTHESIS: when the player's ship ID is in the player's team list and that ship qualifies,
// marks it as controlled by the player again.
// FUNCTION: STARFLEETOP 0x004bbbc6
void fn_004bbbc6()
{
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	if (player)
	{
		tID id = player->vfunction12();
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(id);
		if (ship)
		{
			bool found = false;
			std::vector<int> *ships = gObject_0090be60->fn_00426f1a(player->fTeam);
			for (std::vector<int>::iterator it = ships->begin(); it != ships->end(); it++)
			{
				tID other = *it;
				tEntityShip *member = (tEntityShip *)g_008e1060.fn_0042496f(other);
				if (member)
				{
					fn_00437d8d_Object *system = member->field_ad4->vfunction83();
					if (system && !system->fn_00437d8d() && !member->fn_00419c87() && id == other)
					{
						found = true;
						break;
					}
				}
			}
			// HYPOTHESIS: ship is tested again here; without it the compiler drops the flag.
			if (ship && found)
			{
				if (ship->vfunction12() == -1)
					ship->vfunction13(player->fID);
				((tObject_0042496f *)ship)->fn_004168ff(ship->vfunction12());
				// MATCH-ONLY: the local pointer; it gives the registers of the original up to this call.
				tEntityMgr *mgr = &g_008e1060;
				mgr->mMarkIDasControledByPlayer(id);
				((tPhysicalEntity *)player)->fn_004102d9(0x20000, id, 0, 0, 0);
			}
		}
	}
}
