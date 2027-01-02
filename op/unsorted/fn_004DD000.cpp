#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tESG2.h"
#include "unsorted/tShipSystems.h"

// FUNCTION: STARFLEETOP 0x004dd1e5
bool tESG2::vfunction134()
{
	bool result = false;
	int i = 0;
	if (field_4c0 == 0 && vfunction106() > 0
		&& ((tShipSystems *)field_2c)->vfunction132() >= 0.0f
		&& vfunction64())
	{
		char count = vfunction106();
		for (; i < count; i++)
		{
			if (field_480[i] < 1e-06)
			{
				result = true;
				break;
			}
		}
	}
	return result;
}

// HYPOTHESIS: puts the first two entries in order of field_480, lowest first.
// FUNCTION: STARFLEETOP 0x004dd269
void tESG2::fn_004dd269()
{
	if (vfunction106() > 1 && field_480[0] > field_480[1])
	{
		fn_004d871f(&field_480[0], &field_480[1]);
		fn_004d871f(&field_490[0], &field_490[1]);
		fn_004d871f(&field_4d0[0], &field_4d0[1]);
		fn_004d8732(&field_4b0[0], &field_4b0[1]);
		fn_004d8732(&field_4a0[0], &field_4a0[1]);
		fn_004d8732(&field_470[0], &field_470[1]);
	}
}

// HYPOTHESIS: a float constant (1.0) kept at its own address next to tESG2's vftable, not a pooled literal.
extern const float g_007a6da4;

// FUNCTION: STARFLEETOP 0x004dd30d
int tESG2::vfunction156()
{
	int total = 0;
	int count = vfunction106();
	for (int i = 0; i < count; i++)
	{
		if (field_490[i] > 0.0f && field_490[i] <= g_007a6da4)
			total += field_4a0[i];
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x004dd352
int tESG2::vfunction157(int param_1, int param_2, int* param_3)
{
	int count = vfunction106();
	for (int i = 0; i < count; i++)
	{
		if (field_470[i] != -1 && field_4b0[i] == param_2)
		{
			if (param_1 <= field_4a0[i])
			{
				if (param_3)
					*param_3 += param_1;
				field_4a0[i] -= param_1;
				return 0;
			}
			if (param_3)
				*param_3 += field_4a0[i];
			param_1 -= field_4a0[i];
			field_4a0[i] = 0;
		}
	}
	return param_1;
}

// FUNCTION: STARFLEETOP 0x004dd3cb
void tESG2::fn_004dd3cb(int aIndex)
{
	if (field_4a0[aIndex] > 0 && field_490[aIndex] <= g_007a6da4)
		field_4a0[aIndex] -= fn_004dda82(field_4a0[aIndex], field_4f4[field_4b0[aIndex]]);
}

// FUNCTION: STARFLEETOP 0x004dd414
int tESG2::fn_004dd414()
{
	int count = 0;
	for (int i = 0; i < 4; i++)
	{
		if (field_480[i] > 1e-07f)
			count++;
	}
	return count;
}

// HYPOTHESIS: the float argument is unused; the body only runs 0x004dd3cb on each of the four entries.
// FUNCTION: STARFLEETOP 0x004dd438
void tESG2::fn_004dd438(float param_1)
{
	for (int i = 0; i < 4; i++)
		fn_004dd3cb(i);
}

#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Mine.h"
#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tObject_0090be60.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;

int fn_004e12a0(float range, char param_2, char param_3);
bool fn_004e12f6(float range, int param_2);

// HYPOTHESIS: the field of param_1 meets param_2 no farther than param_4 away. A weapon entity
// takes a create message for what the field spends on it (a hellbore, kind 0x15 or 0x16, damages
// the ship through the field instead), a ship takes one for param_3 or for what its hull is worth,
// and a mine goes off against the field. param_5 adds up what the field spends on ships. The symbol
// table lists the address under the message's destructor, but it only has locals of that type.
// FUNCTION: STARFLEETOP 0x004dd451
void tESG2::fn_004dd451(tEntityShip* param_1, tEntity* param_2, float param_3, float param_4, int* param_5)
{
	if (param_2 == 0)
		return;
	int team = param_1->fTeam;
	int id = param_2->fID;
	float range = g_008e1060.mGetDistanceFromEntities(param_1, param_2);
	int largest = -1;
	if (!param_1->fn_0041584e(&largest) || range > param_4)
		return;
	// HYPOTHESIS: the int at +0x1bc is a weapon entity's type, as in tPhaserBank's 0x004e2cfb.
	if ((param_2->fClassification & 4)
		&& ((param_2->fProperties & 2)
			|| *(int*)((tEntity_Weapon*)param_2)->field_0x1bc == 0x15
			|| *(int*)((tEntity_Weapon*)param_2)->field_0x1bc == 0x16))
	{
		if (gObject_0090be60->fn_00427669(param_2, team) != 1
			&& gObject_0090be60->fn_00427669(param_2, team) != 2
			&& gObject_0090be60->fn_00427669(param_2, team) != 3)
		{
			int type = *(int*)((tEntity_Weapon*)param_2)->field_0x1bc;
			if (type != 15 && type != 16 && type != 17 && type != 0 && type != 1 && type != 2 && type != 3
				&& type != 4 && type != 6 && type != 7 && type != 5 && type != 0x15 && type != 0x16 && type != 40)
			{
				int spent = 0;
				int strength = ((tPhysicalEntity*)param_2)->vfunction23() >> 6;
				param_1->fn_004157ee(strength, largest, (int)&spent);
				float angle = fn_004d786e();
				tNetMsg_kCreateDirect msg;
				msg.field_0x4 = id;
				msg.field_0x8 = g_008e1060.mGetNextPlayerID();
				msg.field_0xd = field_c4;
				msg.field_0xc = (unsigned char)fWeaponType;
				msg.field_0xe = field_fc;
				msg.field_0x14 = 8;
				msg.field_0x10 = spent + (spent == strength ? 2 : 0);
				gNetControl.mQueueMsg(&msg, 6, vfunction37(), angle * 3.0f);
				if (spent >= strength)
					gObject_0090be60->fn_00427648(id, team);
				else
					gObject_0090be60->fn_0042755c(team, id, strength - spent);
			}
		}
		int kind = *(int*)((tEntity_Weapon*)param_2)->field_0x1bc;
		if (kind == 0x15 || kind == 0x16)
		{
			int sourceID = ((tEntity_Seeker*)param_2)->vfunction68();
			int targetID = param_2->vfunction12();
			int damage = ((tEntity_Seeker*)param_2)->vfunction71();
			if (damage < 0)
				damage = -damage;
			tEntityShip* source = (tEntityShip*)g_008e1060.fn_0042496f(sourceID);
			tEntityShip* target = (tEntityShip*)g_008e1060.fn_0042496f(targetID);
			range = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), source);
			float distance = g_008e1060.mGetDistanceFromEntities(source, target);
			bool overloaded = fn_004e12f6(distance, damage);
			int left = fn_004e12a0(range, overloaded, source->fn_00419c87());
			for (int i = 3; i >= 0; i--)
			{
				if (left == 0)
					break;
				left = param_1->fn_004157ee(left, i, 0);
			}
			tPhysicalEntity* ship = (tPhysicalEntity*)g_008e1060.fn_00424a24(param_1);
			tPhysicalEntity* seeker = (tPhysicalEntity*)g_008e1060.fn_00424a24(param_2);
			gObject_0090be60->fn_00427648(id, team);
			int ownerID = ((tEntity*)vfunction33())->fID | (largest << 16);
			unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
			seeker->vfunction27(ownerID, g_008e1060.fn_004245e1(seeker, ship), 0x2080, seed, 5);
			if (left != 0)
			{
				unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
				tID seekerID = seeker->fID;
				ship->vfunction27(seekerID,g_008e1060.fn_004245e1(ship, seeker), left, seed, 2);
			}
		}
	}
	else if (param_2->fClassification & 2)
	{
		if (gObject_0090be60->fn_00427669(param_2, team) != 1
			&& gObject_0090be60->fn_00427669(param_2, team) != 2
			&& gObject_0090be60->fn_00427669(param_2, team) != 3)
		{
			tEntityShip* ship = (tEntityShip*)g_008e1060.fn_004249c0(param_2);
			if (ship != 0)
			{
				int spent = 0;
				int strength;
				if (ship->fn_00419c87())
				{
					strength = (ship->vfunction23() + 0x7f) >> 7;
					param_1->fn_004157ee(strength, largest, (int)&spent);
				}
				else
				{
					strength = ship->vfunction23() >> 6;
					spent = (int)param_3;
					*param_5 += spent;
				}
				float angle = fn_004d786e();
				tNetMsg_kCreateDirect msg;
				msg.field_0x4 = id;
				msg.field_0x8 = g_008e1060.mGetNextPlayerID();
				msg.field_0xd = field_c4;
				msg.field_0xc = (unsigned char)fWeaponType;
				msg.field_0xe = field_fc;
				msg.field_0x14 = 8;
				msg.field_0x10 = spent;
				double delay = angle * 3.0f;
				gNetControl.mQueueMsg(&msg, 6, vfunction37(), delay);
				if (spent >= strength)
					gObject_0090be60->fn_00427648(id, team);
				else
					gObject_0090be60->fn_0042755c(team, id, strength - spent);
			}
		}
	}
	else if (param_2->fClassification & 0x4000)
	{
		int left = param_1->fn_004157ee(((tEntity_Mine*)param_2)->fn_004129db(), largest, 0);
		tPhysicalEntity* ship = (tPhysicalEntity*)g_008e1060.fn_00424a24(param_1);
		tPhysicalEntity* mine = (tPhysicalEntity*)g_008e1060.fn_00424a24(param_2);
		gObject_0090be60->fn_00427648(id, team);
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		tID shipID = ship->fID;
		mine->vfunction27(shipID,g_008e1060.fn_004245e1(mine, ship), 0x1900, seed, 5);
		if (left != 0)
		{
			unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
			tID mineID = mine->fID;
			ship->vfunction27(mineID,g_008e1060.fn_004245e1(ship, mine), left, seed, 8);
		}
	}
}

// HYPOTHESIS: a float constant (0.125) at its own address, as g_007a6da4.
extern const float g_007a6da8;

// FUNCTION: STARFLEETOP 0x004dda6f
float fn_004dda6f(int aValue)
{
	// HYPOTHESIS: the test of the argument is kept although both branches return the same constant.
	if (aValue)
		return g_007a6da8;
	return g_007a6da8;
}

// FUNCTION: STARFLEETOP 0x004dda7b
float fn_004dda7b()
{
	return g_007a6da4;
}

// 0x004dda82 (tESG2::fn_004dda82) is not written yet. Its code is understood, and a build has the
// original's calls, branches and blocks in 542 of 547 bytes; what differs is the registers (the
// harness scores such a build 0%, since the sizes differ). The original keeps the owner (slot 33) at
// ebp-0x10 and gives edi to the target count and ebx to the list pointer and the contact count; the
// build keeps the owner in ebx throughout and the two counts in memory.
// Shape that is right: `if (param_1 - spent > 0)` nested twice, not early returns; both lists by
// index, not a stepped pointer; the weapon's fID in a local; *it read twice.
// Tried without effect: the declarations at the top or in the loops; continue; mFindID or the table
// itself; a second variable for the owner; a reference to *it; an inline helper for the two loops, for the contact list or for 0x00427623; one index, count and entity for all loops.
// Only a local copy of *it moves the owner to memory, but it takes ebx in the last loop itself.

// FUNCTION: STARFLEETOP 0x004ddcc5
// FUNCTION: STARFLEETOP 0x004ddcb9
// FUNCTION: STARFLEETOP 0x004ddcaf
tESG_Creator g_ESG_Creator;
