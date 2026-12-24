#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"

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
