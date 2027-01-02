#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tWeaponsOfficerSystem.h"
#include "unsorted/fn_0043d2e8_owner.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tNetMsg_kHoldPosition.h"
#include "unsorted/tNetMsg_kOrbit.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tNetMsg_kSetTurningAndFiringSpeed.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: what tEntity slot 7 returns; only its slot 3, which takes one int, is called here.
class fn_004bb583_object
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4(int aValue);
};
extern int gValue_0090b670;
extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern char g_00917e74;
extern char g_0090bf20;
extern tScrollText_Base* g_0096908c;
extern float g_00795bf0;
extern const unsigned char g_007a1738[4];	// HYPOTHESIS: the text's colour
char fn_0046a9f3();
void fn_005d80e0( void * );

// MATCH-ONLY: the clock read through a local in an inline function; the original loads both
// sides of the comparison, and a direct read of the global is folded into it.
static inline double fn_inline_gameTime()
{
	double now = g_00c7c150;
	return now;
}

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

namespace tState_Namespace_Tactical
{
// HYPOTHESIS: steps the turning and the firing speed by the signs of the arguments and sends both.
// The two getters are the officers' slots, called with ecx = 0x0090bed8 as in tTurnRateBar's slot 55.
// FUNCTION: STARFLEETOP 0x004bb3b3
void tState_Tactical::fn_004bb3b3(int turning, int firing)
{
	if (gNetControl.fn_004317bd())
	{
		tNetMsg_kSetTurningAndFiringSpeed msg;
		msg.field_0x4 = ((tAITractorOfficer *)((char *)&g_0090bed8 - 0x14))->tAITractorOfficer::vfunction6_for_tExtraEnergyRequest();
		msg.field_0x8 = ((tAIECMOfficer *)((char *)&g_0090bed8 - 0x14))->tAIECMOfficer::vfunction3_for_tExtraEnergyRequest();
		if (turning > 0)
			msg.field_0x4 += 0.1f;
		else if (turning < 0)
			msg.field_0x4 -= 0.1f;
		if (firing > 0)
			msg.field_0x8 += 0.1f;
		else if (firing < 0)
			msg.field_0x8 -= 0.1f;
		gNetControl.mQueueMsg(&msg, 0x20, -1, 0.0);
		// MATCH-ONLY: the shared empty body at 0x005d80e0, called with the object in ecx.
		typedef void (__fastcall *fn_005d80e0_Call)(void *);
		((fn_005d80e0_Call)::fn_005d80e0)(this);
	}
}
}

// FUNCTION: STARFLEETOP 0x004bb44b
void fn_004bb44b()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship)
	{
		tWeaponsOfficerSystem *weapons = ship->field_ad4->vfunction78();
		if (fn_0046a9f3() && ((fn_0043d2e8_owner *)weapons)->fn_0043d2e8())
			weapons->fn_0043ce89(true);
		else
			weapons->fn_0043ce89(false);
	}
}

namespace tState_Namespace_Tactical
{
// FUNCTION: STARFLEETOP 0x004bb497
void tState_Tactical::fn_004bb497()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (field_494 < fn_inline_gameTime())
	{
		field_494 = fn_inline_gameTime() + 0.75;
		if (ship)
		{
			tCloakSystem *cloak = ship->field_ad4->vfunction95();
			if (cloak)
			{
				if (cloak->vfunction64() == 1)
					cloak->vfunction63();
				else
					cloak->vfunction62();
			}
		}
	}
}
}

// FUNCTION: STARFLEETOP 0x004bb511
void fn_004bb511()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship && ship->field_0x86c >= 8 && ship->field_0x86c <= 0xf)
		ship->field_0xad4->vfunction77()->fn_0043b7fe();
}

// FUNCTION: STARFLEETOP 0x004bb553
void fn_004bb553()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship)
		ship->field_0xad4->vfunction80()->fn_0043c722();
}

// FUNCTION: STARFLEETOP 0x004bb583
void fn_004bb583()
{
	tNetMsg_kHoldPosition msg;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship)
	{
		fn_004bb583_object *object = (fn_004bb583_object *)ship->vfunction8();
		if (object)
			object->vfunction4(2);
		msg.field_4 = ship->vfunction12();
		ship->fn_00414d2f(&msg);
	}
}

// FUNCTION: STARFLEETOP 0x004bb5d6
void fn_004bb5d6()
{
	tNetMsg_kOrbit msg;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship)
	{
		fn_004bb583_object *object = (fn_004bb583_object *)ship->vfunction8();
		if (object)
			object->vfunction4(1);
		msg.field_4 = ship->vfunction12();
		ship->fn_00414cf5(&msg);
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

// FUNCTION: STARFLEETOP 0x004bb664
void fn_004bb664()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (ship)
	{
		tObject_0043c0f2 *object = ship->field_0xad4->vfunction80();
		object->fn_0043c56c(1);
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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004bb718 _$E16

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

// Switches the mode of the hardpoints' weapons of types 8 to 14 between 12 and 13, as the defense
// panel's 0x1004d does.
// FUNCTION: STARFLEETOP 0x004bb7cb
void fn_004bb7cb()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		int mode;
		if (ship->field_ad8)
		{
			ship->field_ad8 = false;
			mode = 13;
		}
		else
		{
			ship->field_ad8 = true;
			mode = 12;
			ship->fn_00419e4a(0x19);
		}
		for (int i = 0; i < 25; i++)
		{
			tBaseWeapon *weapon = (tBaseWeapon *)ship->field_ad4->vfunction147(i + 0x31);
			if (weapon && weapon->fWeaponType >= 8 && weapon->fWeaponType <= 14)
			{
				int type = weapon->vfunction13();
				if (mode == 12 || type == 0x2c || type == 0x32 || type == 0x2d || type == 0x2e
					|| type == 0x31 || type == 0x2f || type == 0x30)
					weapon->vfunction65(mode);
			}
		}
	}
}

// HYPOTHESIS: a free __stdcall function; it pops its argument and does not read ecx.
// FUNCTION: STARFLEETOP 0x004bb878
void __stdcall fn_004bb878(int param_1)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
	if (ship)
	{
		tSensorGroupSystem *sensors = ship->field_ad4->vfunction84();
		if (sensors)
		{
			switch (param_1)
			{
			case 0:
				sensors->fn_0043e642(6);
				break;
			case 1:
				sensors->fn_0043e6ce(6);
				break;
			case 2:
				sensors->fn_0043e642(3);
				sensors->fn_0043e6ce(3);
				break;
			}
		}
	}
}

// Calls slot 99 of the shield group for one shield (0 to 5) or for each of a set of them (6 to 9)
// when all of those are up, else slot 98.
// HYPOTHESIS: a free __stdcall function; it pops its argument and does not read ecx.
// FUNCTION: STARFLEETOP 0x004bb8d9
void __stdcall fn_004bb8d9(int param_1)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
	if (ship)
	{
		tShieldGroup *shields = (tShieldGroup *)ship->field_ad4->vfunction93();
		if (shields)
		{
			if (param_1 < 6)
			{
				if (shields->vfunction97(param_1 + 0x37))
					shields->vfunction100(param_1 + 0x37);
				else
					shields->vfunction99(param_1 + 0x37);
				return;
			}
			switch (param_1)
			{
			case 6:
				if (shields->vfunction97(0x37) && shields->vfunction97(0x38) && shields->vfunction97(0x3c))
				{
					shields->vfunction100(0x37);
					shields->vfunction100(0x38);
					shields->vfunction100(0x3c);
				}
				else
				{
					shields->vfunction99(0x37);
					shields->vfunction99(0x38);
					shields->vfunction99(0x3c);
				}
				break;
			case 7:
				if (shields->vfunction97(0x3a) && shields->vfunction97(0x39) && shields->vfunction97(0x3b))
				{
					shields->vfunction100(0x3a);
					shields->vfunction100(0x39);
					shields->vfunction100(0x3b);
				}
				else
				{
					shields->vfunction99(0x3a);
					shields->vfunction99(0x39);
					shields->vfunction99(0x3b);
				}
				break;
			case 8:
				if (shields->vfunction97(0x38) && shields->vfunction97(0x39))
				{
					shields->vfunction100(0x38);
					shields->vfunction100(0x39);
				}
				else
				{
					shields->vfunction99(0x38);
					shields->vfunction99(0x39);
				}
				break;
			case 9:
				if (shields->vfunction97(0x3c) && shields->vfunction97(0x3b))
				{
					shields->vfunction100(0x3c);
					shields->vfunction100(0x3b);
				}
				else
				{
					shields->vfunction99(0x3c);
					shields->vfunction99(0x3b);
				}
				break;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004bbab9
void fn_004bbab9()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay && bay->vfunction107() > 0 && bay->vfunction10() > 0)
		{
			bay->field_4c8 = 2;
			bay->fn_00450021();
			g_0084b47c->vfunction7(0x3e, -1);
		}
	}
}

// FUNCTION: STARFLEETOP 0x004bbb17
void fn_004bbb17()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay)
			bay->fn_0045063f();
	}
}

// FUNCTION: STARFLEETOP 0x004bbb3f
void fn_004bbb3f()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay)
			bay->fn_004503ae();
	}
}

// FUNCTION: STARFLEETOP 0x004bbb67
void fn_004bbb67()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay)
			bay->fn_0045013d();
	}
}

// FUNCTION: STARFLEETOP 0x004bbb8f
void fn_004bbb8f()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_ad4->vfunction88();
		if (bay)
		{
			bay->fn_0044f93c();
			g_0084b47c->vfunction7(0x3e, -1);
		}
	}
}

// HYPOTHESIS: when the player's ship ID is in the player's team list and that ship qualifies,
// marks it as controlled by the player again. Differs in one instruction: the original loads the manager from edi for
// 0x004248b5. With g_008e1060 there too, all is right but esi and edi are swapped: a tie that one more use of the iterator
// in the loop (comparing id with *it) turns round. No other loop, flag, inline-helper or local-pointer form tried did.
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
			for (std::vector<int>::iterator it = ships->begin(); it != ships->end(); )
			{
				tID other = *it;
				tEntityShip *member = (tEntityShip *)g_008e1060.fn_0042496f(other);
				// MATCH-ONLY: advancing on each path keeps the manager in edi and the iterator in esi.
				if (!member)
				{
					++it;
					continue;
				}
				fn_00437d8d_Object *system = member->field_ad4->vfunction83();
				if (system && !system->fn_00437d8d() && !member->fn_00419c87() && id == other)
				{
					found = true;
					break;
				}
				++it;
			}
			// HYPOTHESIS: ship is tested again here; without it the compiler drops the flag.
			if (ship && found)
			{
				if (ship->vfunction12() == -1)
					ship->vfunction13(player->fID);
				((tObject_0042496f *)ship)->fn_004168ff(ship->vfunction12());
				g_008e1060.mMarkIDasControledByPlayer(id);
				((tPhysicalEntity *)player)->fn_004102d9(0x20000, id, 0, 0, 0);
			}
		}
	}
}

// HYPOTHESIS: a free __stdcall function; it pops its argument and does not read ecx.
// FUNCTION: STARFLEETOP 0x004bbcc1
void __stdcall fn_004bbcc1(int param_1)
{
	g_0084b47c->vfunction7(0x77, -1);
	if (gNetControl.fn_004317bd())
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
		{
			if (!ship->vfunction32() && ship->field_ad4 && !((tShipSystems *)ship->field_ad4)->vfunction44())
				ship->fn_004168cc(param_1, 0);
			else if (ship->vfunction32())
				g_0096908c->vfunction6("NoFireCloak", (long)g_007a1738, g_00795bf0);
			else
				g_0096908c->vfunction6("GeneralFail", (long)g_007a1738, g_00795bf0);
		}
	}
}

// FUNCTION: STARFLEETOP 0x004bbd5e
void fn_004bbd5e()
{
	g_00917e74 = 1;
	for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
	{
		tEntity *other = g_008e1060.fn_004249c0(entity);
		if (other && !(other->fClassification & 8))
		{
			((tState_Namespace_Tactical::tCameraMgr *)gObject_00918888)->vfunction15(other->fID);
			break;
		}
	}
}

// Selects the entity nearest to the player's: of kind 3 a ship with the relation 5 or 6 to the
// player's team, of kinds 4 and 5 an entity whose owner has the relation 1 to 3.
// HYPOTHESIS: a free __stdcall function; it pops its argument and does not read ecx.
// FUNCTION: STARFLEETOP 0x004bbda1
void __stdcall fn_004bbda1(int param_1)
{
	int nearestID = -1;
	float nearest = 100000.0f;
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	if (player)
	{
		int team = player->fTeam;
		for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
		{
			if (entity != player)
			{
				switch (param_1)
				{
				case 4:
				case 5:
					if ((entity->fClassification & 4) && (entity->fProperties & 2))
					{
						tEntity *owner = g_008e1060.mFindID(entity->vfunction12());
						if (owner)
						{
							int ownerTeam = owner->fTeam;
							int relation = gObject_0090be60->fn_00427581(ownerTeam, team);
							if (relation == 2 || relation == 3 || relation == 1)
							{
								float distance = g_008e1060.mGetDistanceFromEntities(player, entity);
								if (nearest > distance)
								{
									nearest = distance;
									nearestID = entity->fID;
								}
							}
						}
					}
					break;
				case 3:
					tEntity *ship = g_008e1060.fn_004249c0(entity);
					if (ship)
					{
						int shipTeam = ship->fTeam;
						int relation = gObject_0090be60->fn_00427581(shipTeam, team);
						if (relation == 5 || relation == 6)
						{
							float distance = g_008e1060.mGetDistanceFromEntities(player, entity);
							if (nearest > distance)
							{
								nearest = distance;
								nearestID = entity->fID;
							}
						}
					}
					break;
				}
			}
		}
		if (nearestID > 0)
		{
			switch (param_1)
			{
			case 3:
			case 4:
				tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_004249c0(player);
				if (ship)
					ship->fn_004168ff(nearestID);
				break;
			}
		}
	}
}

namespace tState_Namespace_Tactical
{
// FUNCTION: STARFLEETOP 0x004bbed7
void tState_Tactical::fn_004bbed7(int aDirection, int aKind)
{
	int id = -1;
	bool found = false;
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	tEntity *entity = player;
	int playerID = ((tObject_00525081 *)&g_008e1060)->fn_00525081();
	if (aDirection == 0)
	{
		if (player)
			((tObject_0042496f *)player)->fn_004168ff(-1);
		return;
	}
	if (player)
	{
		if (player->fn_0041045f())
		{
			fn_004bc197();
			return;
		}
		tEntity *target = g_008e1060.mFindID(player->vfunction12());
		if (target)
			entity = aDirection > 0 ? target->fPrev : (tEntity *)target->fField0C;
		while (entity && !found)
		{
			id = entity->fID;
			if (id != playerID && (entity->fProperties & 2))
			{
				tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
				switch (aKind)
				{
				case 1:
					if (ship && ship->vfunction70() < 13)
					{
						found = true;
						continue;
					}
					break;
				case 2:
					if (ship && ship->vfunction70() < 13)
					{
						int shipTeam = ship->fTeam;
						int relation = gObject_0090be60->fn_00427581(shipTeam, player->fTeam);
						if (relation == 2 || relation == 3 || relation == 1)
						{
							found = true;
							continue;
						}
					}
					break;
				case 3:
					if (ship && ship->vfunction70() < 13)
					{
						int shipTeam = ship->fTeam;
						int relation = gObject_0090be60->fn_00427581(shipTeam, player->fTeam);
						if (relation == 5 || relation == 6)
						{
							found = true;
							continue;
						}
					}
					break;
				case 0:
					if (!ship || ship->vfunction70() < 13)
					{
						found = true;
						continue;
					}
					break;
				}
			}
			entity = aDirection > 0 ? entity->fPrev : (tEntity *)entity->fField0C;
		}
		if (!found)
		{
			// MATCH-ONLY: the cast to tHexPoint; 0x005e8f21 is claimed as its accessor. Here it
			// returns the last entity of the list.
			entity = aDirection > 0 ? g_008e1060.fn_0055f269() : (tEntity *)((tHexPoint *)&g_008e1060)->fn_005e8f21();
			while (entity && !found)
			{
				id = entity->fID;
				if (id != playerID && (entity->fProperties & 2))
				{
					tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
					switch (aKind)
					{
					case 1:
						if (ship && ship->vfunction70() < 13)
						{
							found = true;
							continue;
						}
						break;
					case 2:
						if (ship && ship->vfunction70() < 13)
						{
							int shipTeam = ship->fTeam;
							int relation = gObject_0090be60->fn_00427581(shipTeam, player->fTeam);
							if (relation == 2 || relation == 3 || relation == 1)
							{
								found = true;
								continue;
							}
						}
						break;
					case 3:
						if (ship && ship->vfunction70() < 13)
						{
							int shipTeam = ship->fTeam;
							int relation = gObject_0090be60->fn_00427581(shipTeam, player->fTeam);
							if (relation == 5 || relation == 6)
							{
								found = true;
								continue;
							}
						}
						break;
					case 0:
						if (!ship || ship->vfunction70() < 13)
						{
							found = true;
							continue;
						}
						break;
					}
				}
				entity = aDirection > 0 ? entity->fPrev : (tEntity *)entity->fField0C;
			}
		}
		if (entity)
			((tObject_0042496f *)player)->fn_004168ff(id);
	}
	else if (g_0090bf20)
		fn_004bc197();
}
}
