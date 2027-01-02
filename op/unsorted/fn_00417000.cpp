// Unit:      unsorted/fn_00417000.cpp
// Functions: 0x00417582 to 0x00417ee8, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// MATCH-ONLY: declares fn_00417ee8 for this unit alone; other units see no change.
#define tEntityShip_fn_00417ee8_member
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Mine.h"
#include "unsorted/tEntity_Transporter.h"
#include "unsorted/tObject_0040ce21.h"
#include "Source/shipsys/tractor.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/fn_004255b5_class.h"
#include "unsorted/SharedEnums.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern fn_004255b5_class gObject_008f5170;
extern tScrollText_Base *g_0096908c;
extern const char g_00796e90[];
extern float g_00795bf0;

// HYPOTHESIS: turns three angles by the ship's rates (30 steps to the unit of time), up to their
// targets. The first block stores its target in the second value, as the original does.
// FUNCTION: STARFLEETOP 0x00417582
void tEntityShip::fn_00417582(short *param_1, short *param_2, short *param_3, float param_4)
{
	if (field_948[0] != field_948[1])
	{
		float delta = param_4 * field_948[6] * 30.0f;
		if (field_948[6] >= 0.0f && delta + field_948[0] > field_948[1])
		{
			delta = field_948[1] - field_948[0];
			field_948[2] = field_948[1];
		}
		else if (field_948[6] < 0.0f && delta + field_948[0] < field_948[1])
		{
			delta = field_948[1] + field_948[0];
			field_948[0] = field_948[1];
		}
		else
			field_948[0] += delta;
		*param_1 += delta;
	}
	if (field_948[2] != field_948[3])
	{
		float delta = param_4 * field_948[7] * 30.0f;
		if (field_948[7] >= 0.0f && delta + field_948[2] >= field_948[3])
		{
			delta = field_948[3] - field_948[2];
			field_948[2] = field_948[3];
		}
		else if (field_948[7] < 0.0f && delta + field_948[2] <= field_948[3])
		{
			delta = field_948[3] + field_948[2];
			field_948[2] = field_948[3];
		}
		else
			field_948[2] += delta;
		*param_2 += delta;
	}
	if (field_948[4] != field_948[5])
	{
		float delta = param_4 * field_948[8] * 30.0f;
		if (field_948[8] >= 0.0f && delta + field_948[4] > field_948[5])
		{
			delta = field_948[5] - field_948[4];
			field_948[4] = field_948[5];
		}
		else if (field_948[8] < 0.0f && delta + field_948[4] < field_948[5])
		{
			delta = field_948[5] + field_948[4];
			field_948[4] = field_948[5];
		}
		else
			field_948[4] += delta;
		*param_3 += delta;
	}
}

extern "C" double sin(double);

// HYPOTHESIS: an inline conversion of degrees to the 65536 units of a turn; the statics below are
// filled at run time with folded constants, as an inline call's result is.
inline short fn_inline_degrees(float aDegrees)
{
	float turns = aDegrees / 360.0f;
	return (short)(turns * 65536.0f);
}

// HYPOTHESIS: wobbles the ship: three phases in degrees advance by the rates given, the strength
// of each axis moves towards its target, and the angles are the cosines times one degree or less
// (65536 to the turn).
// MATCH-ONLY: the last two products are grouped by hand; without the parentheses the compiler picks
// another order for the strength and the scale.
// FUNCTION: STARFLEETOP 0x004177cb
void tEntityShip::fn_004177cb(float param_1, float param_2, float param_3, float param_4)
{
	static short maxX = fn_inline_degrees(1.0f);
	static short maxY = maxX;
	static short maxZ = fn_inline_degrees(0.625f);

	fn_owner_slot79_result *helm = (fn_owner_slot79_result *)field_ad4->vfunction79();
	if (helm)
	{
		if (helm->fn_0043c019() && field_a28[0] < 0.99f)
		{
			field_a28[0] = 1.0f;
			field_a28[1] = 1.0f;
			field_a28[2] = 1.0f;
		}
		else if (!helm->fn_0043c019() && field_a28[0] > 0.99f)
		{
			field_a28[0] = 0.0f;
			field_a28[1] = 0.0f;
			field_a28[2] = 0.0f;
		}
	}

	field_948[9] += param_1 * param_4;
	field_948[10] += param_2 * param_4;
	field_948[11] += param_3 * param_4;
	if (field_948[9] > 360.0f)
		field_948[9] -= 360.0f;
	if (field_948[10] > 360.0f)
		field_948[10] -= 360.0f;
	if (field_948[11] > 360.0f)
		field_948[11] -= 360.0f;

	if (field_a28[0] > field_a34[0])
	{
		field_a34[0] += param_4 * 15.0f;
		if (field_a34[0] > field_a28[0])
			field_a34[0] = field_a28[0];
	}
	else if (field_a28[0] < field_a34[0])
	{
		field_a34[0] -= param_4 * 15.0f;
		if (0.0f > field_a34[0])
			field_a34[0] = 0.0f;
	}
	if (field_a28[1] > field_a34[1])
	{
		field_a34[1] += param_4 * 15.0f;
		if (field_a34[1] > field_a28[1])
			field_a34[1] = field_a28[1];
	}
	else if (field_a28[1] < field_a34[1])
	{
		field_a34[1] -= param_4 * 15.0f;
		if (0.0f > field_a34[1])
			field_a34[1] = 0.0f;
	}
	if (field_a28[2] > field_a34[2])
	{
		field_a34[2] += param_4 * 15.0f;
		if (field_a34[2] > field_a28[2])
			field_a34[2] = field_a28[2];
	}
	else if (field_a28[2] < field_a34[2])
	{
		field_a34[2] -= param_4 * 15.0f;
		if (0.0f > field_a34[2])
			field_a34[2] = 0.0f;
	}

	float x, y, z;
	y = field_948[10] * 0.01745328f;
	z = field_948[11] * 0.01745328f;
	x = field_948[9] * 0.01745328f;
	field_92a = (short)(sin(x) * maxX * field_a34[0]);
	field_92c = (short)(maxY * (field_a34[1] * sin(y)));
	field_92e = (short)(field_a34[2] * (maxZ * sin(z)));
}

// FUNCTION: STARFLEETOP 0x00417b2a
void tEntityShip::vfunction72(tPoint3 *param_1, float param_2)
{
	tObject_0045565f *item = g_0090be5c->dc_GetClump(field_0x194);
	if (item)
		*param_1 = item->field_0x10;
}

// HYPOTHESIS: runs down the time the ship has left after its death, or moves the ship by its own
// speed (or its tractor clump's) and the push at 0x198, and keeps the speed it made.
// FUNCTION: STARFLEETOP 0x00417bc6
void tEntityShip::vfunction6(float aValue)
{
	if (field_a8c && (field_a90 -= aValue) < 0.0f)
	{
		fn_004165b7();
		return;
	}
	if (aValue > 0.0f)
	{
		tPoint3 move;
		if (field_0x194 == -1)
			vfunction73(&move, aValue);
		else
			vfunction72(&move, aValue);
		tPoint3 position = fCurrPos;
		move = move + field_0x198;
		field_0x198.mSet(0.0f, 0.0f, 0.0f);
		if (vfunction59() >= 0 && vfunction63() >= 4.01f * 10.0)
		{
			int id = fID;
			if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
				g_0096908c->vfunction5("WeaselWarning", 1, (long)g_00796e90, g_00795bf0);
			vfunction61();
		}
		field_ac8 = (int)(move.mLength() / aValue * 100.0f) * 0.01f;
		position = position + move;
		fn_00417d3f(position);
		gObject_008f5170.fn_004257b4(this);
	}
}

// HYPOTHESIS: keeps the current position as the last one and moves the entity to the point.
// FUNCTION: STARFLEETOP 0x00417d3f
void tEntity::fn_00417d3f(const tPoint3 &aPoint)
{
	fLastPos = fCurrPos;
	fCurrPos = aPoint;
}

// FUNCTION: STARFLEETOP 0x00417d69
void tEntityShip::fn_00417d69(tPoint3 aPoint, tID aMineID, int aType, bool aTransport)
{
	if (aTransport)
	{
		tEntity_Transporter *transporter = new tEntity_Transporter(fn_00754a9b(), aPoint);
		if (transporter)
		{
			static tObject_0040ce21 marker("Transporting Mine!");
			transporter->fID = g_008e1060.mGetNextPlayerID();
			transporter->fn_0041089e(&fCurrPos);
			tID id = fID;	// HYPOTHESIS: a local; the original loads the ID before the call's vftable
			g_0084b47c->vfunction7(0x34, id);
			g_008e1060.mAddEntity(transporter);
		}
	}
	tEntity_Mine *mine = new tEntity_Mine;
	if (mine)
	{
		static tObject_0040ce21 marker("Mining!");
		mine->fID = aMineID;
		mine->fn_0041089e(&aPoint);
		mine->fn_00412981(fID);
		mine->fn_00412999(aType);
		mine->fn_004129e2();
		g_0084b47c->vfunction7(0x30, fID);
		g_008e1060.mAddEntity(mine);
		fn_00419e4a(6);
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00417ee6 _$E18

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00417ee7 _$E17

// HYPOTHESIS: a member of this class, by the members it reads: it sends units over to the ship given.
// Kind 0 moves boarding parties, 3 moves engineers or a held item, and 1 and 2 are raids on a weapon or
// a system, settled by a roll from 1 to 60 and the defenders the target has for its size.
// FUNCTION: STARFLEETOP 0x00417ee8
void tEntityShip::fn_00417ee8(int aKind, tID aTargetID, int aCount, tID aOtherID, int aFlag)
{
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(aTargetID);
	if (!target)
		return;
	tEntity_Transporter *transporter = new tEntity_Transporter(fn_inline_1c(), aTargetID);
	if (transporter)
	{
		static tObject_0040ce21 marker("Transporting sailors!");
		transporter->fID = g_008e1060.mGetNextPlayerID();
		transporter->fn_0041089e(&fCurrPos);
		g_0084b47c->vfunction7(0x35, fID);
		g_008e1060.mAddEntity(transporter);
	}
	int team = fTeam;
	fn_004a9803_Object *parties = (fn_004a9803_Object *)field_ad4->vfunction83();
	int left = 0;
	if (parties)
		left = parties->fn_004380e2(true);
	if (left < 1 && aKind == 1)
		return;
	if (aKind == 0)
	{
		if (aFlag != 1)
			parties->fn_00438070(aCount, team);
		fn_004a9803_Object *targetParties = (fn_004a9803_Object *)target->field_ad4->vfunction83();
		if (targetParties)
			targetParties->fn_00437a72(aCount, team, fID);
	}
	else if (aKind == 3)
	{
		tEntityShip *other = (tEntityShip *)g_008e1060.fn_0042496f(aOtherID);
		if (aCount == 2)
		{
			if (other)
			{
				tEngineeringOfficerSystem *otherOfficer = other->field_ad4->vfunction76();
				tEngineeringOfficerSystem *officer = field_ad4->vfunction76();
				if (officer && otherOfficer && officer->fn_004182a8())
				{
					otherOfficer->field_b4.vfunction3((float)++otherOfficer->field_b0);
					if (officer->field_b0 == 0)
						((tObject_0042496f_member *)other->field_ad4)->vfunction88();
				}
			}
		}
		else if (other)
		{
			tTransporterSystem *targetTransporters = ((tObject_0042496f_member *)target->field_ad4)->vfunction88();
			tTransporterSystem *otherTransporters = ((tObject_0042496f_member *)other->field_ad4)->vfunction88();
			if (targetTransporters)
			{
				targetTransporters->dc_AddHoldItems(aCount, 1);
				target->fn_004102d9(0x10000, aCount, fID, other->fID, 0);
			}
		}
	}
	else
	{
		// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
		int roll = 1 - (int)((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(-59);
		fn_004a9803_Object *targetParties = (fn_004a9803_Object *)target->field_ad4->vfunction83();
		int defenders = targetParties ? targetParties->fn_004380e2(true) : 0;
		int size;
		switch (target->field_874)
		{
		case kClassFreighter:
		case kClassLightCruiser:
			size = 9;
			break;
		case kClassFrigate:
			size = 6;
			break;
		case kClassDestroyer:
			size = 7;
			break;
		case kClassWarDestroyer:
			size = 8;
			break;
		case kClassHeavyCruiser:
			size = 10;
			break;
		case kClassNewHeavyCruiser:
			size = 10;
			break;
		case kClassHeavyBattlecruiser:
			size = 12;
			break;
		case kClassCarrier:
			size = 14;
			break;
		case kClassDreadnought:
			size = 14;
			break;
		case kClassBattleship:
			size = 16;
			break;
		default:
			size = 10;
			break;
		}
		int bonus = defenders * 9 / size;
		if (bonus > 16)
			bonus = 16;
		roll += bonus;
		if (aKind == 1)
		{
			tIndividualShipSystem **weapons = (tIndividualShipSystem **)target->field_ad4->vfunction57();
			if (aCount < 25 && aCount >= 0 && weapons[aCount] && weapons[aCount]->vfunction56() <= 0)
				return;
		}
		else
		{
			tIndividualShipSystem **systems = target->field_ad4->vfunction56();
			if (aCount < 0x61 && aCount >= 0 && systems[aCount] && systems[aCount]->vfunction56() <= 0)
				return;
		}
		if (parties && ((roll > 10 && roll < 21) || roll > 30))
			parties->fn_00438070(1, team);
		if (roll < 21)
		{
			((tShipSystems *)target->field_ad4)->vfunction146(aCount, 1);
			fn_00419e4a(0x11);
		}
		if (roll > 20)
			fn_00419e4a(0x21);
		if (aKind == 1)
			target->fn_004102d9(0x80, aOtherID, 3, 0, 0);
		else
			target->fn_004102d9(0x80, aOtherID, 4, 0, 0);
	}
}
