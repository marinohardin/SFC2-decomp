// MATCH-ONLY: 0x00419dd2 calls tMatrix::mMult, which the short class leaves out.
#define tvectormath_mult_member
#include "unsorted/tNetMsg_kSendVoice.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0040ce21.h"
#include <stdio.h>

// HYPOTHESIS: a tEntityShip member; it writes the three points at 0x8e8, 0x8f4 and 0x900 of the
// ship's layout, clearing the first and setting the other two from the point given.
// FUNCTION: STARFLEETOP 0x00419818
void tEntityShip::fn_00419818(const tPoint3 &aPoint)
{
	field_8e8.mSet(0.0f, 0.0f, 0.0f);
	field_8f4 = aPoint;
	field_900.x = aPoint.x * 100.0;
	field_900.y = aPoint.y * 100.0;
	field_900.z = aPoint.z * 100.0;
}

// HYPOTHESIS: a tEntityShip member; it fills nine floats from 0x948 with zeros and the three
// values given.
// FUNCTION: STARFLEETOP 0x00419873
void tEntityShip::fn_00419873(short param_1, short param_2, short param_3)
{
	field_948[0] = 0.0f;
	field_948[1] = param_1;
	field_948[2] = 0.0f;
	field_948[3] = param_2;
	field_948[4] = 0.0f;
	field_948[5] = param_3;
	field_948[6] = param_1;
	field_948[7] = param_2;
	field_948[8] = param_3;
}

// HYPOTHESIS: a tEntityShip member; it adds 1.5 to the float at 0x18 of slot 27's record of
// the object at 0xad4, and hands it, cut to a whole number, to its slot 22.
// FUNCTION: STARFLEETOP 0x004198e0
void tEntityShip::fn_004198e0()
{
	static tObject_0040ce21 marker("More power to Ya!");

	tObject_00416d41_ad4 *&object = field_ad4;
	tObject_00416d41_bounds *record = object->vfunction27();
	object->vfunction22((int)(record->field_18 + 1.5f));
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0041994a _$E15

// HYPOTHESIS: a tEntityShip member; when the float at 0x18 of slot 27's record of the object at
// 0xad4 is above zero, it lowers it by 0.5 and hands it, cut to a whole number, to slot 22.
// FUNCTION: STARFLEETOP 0x0041994b
void tEntityShip::fn_0041994b()
{
	static tObject_0040ce21 marker("Whoa!");

	tObject_00416d41_ad4 *&object = field_ad4;
	tObject_00416d41_bounds *record = object->vfunction27();
	if (record->field_18 > 0.0f)
	{
		object->vfunction22((int)(record->field_18 - 0.5f));
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004199c3 _$E17

#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kDeepScan.h"

// HYPOTHESIS: the command 0x27 is the one tPhysicalEntity's message handler reads as a deep scan.
// FUNCTION: STARFLEETOP 0x004199c4
void tEntityShip::vfunction76(int param_1)
{
	tNetMsg_kDeepScan msg;
	msg.fID = fID;
	gNetControl.mQueueMsg(&msg, 0x27, param_1, 0.0);
}

// HYPOTHESIS: a tEntityShip member; for each of 25 hardpoints the object at 0xad4 reports, it
// looks up "HardPoint<n>" on the object at 0x88 and hands the point found to 0x00419a83.
// FUNCTION: STARFLEETOP 0x004199f4
void tEntityShip::fn_004199f4()
{
	if (field_0x88 && field_ad4)
	{
		fn_00419a83_Object **entries = field_ad4->vfunction57();
		if (entries)
		{
			for (int i = 0; i < 25; i++)
			{
				fn_00419a83_Object *entry = entries[i];
				if (entry)
				{
					tPoint3 point;
					char name[80];
					sprintf(name, "HardPoint%d", i + 1);
					if (field_0x88->vfunction10(&point, name))
					{
						entry->fn_00419a83(point);
					}
				}
			}
		}
	}
}

// HYPOTHESIS: a hardpoint entry's setter; it keeps the point 0x004199f4 found for it.
// FUNCTION: STARFLEETOP 0x00419a83
void fn_00419a83_Object::fn_00419a83(tPoint3 aPoint)
{
	field_137 = aPoint;
}

// HYPOTHESIS: a tEntityShip member, by the call to 0x00419c87 on the same object and the members
// it sets.
// FUNCTION: STARFLEETOP 0x00419aa0
void tEntityShip::fn_00419aa0(int aKind)
{
	field_8b4 = 10.0f;
	field_8b8 = 310.0f;
	switch (aKind)
	{
	case 0:
		if (fn_00419c87())
		{
			field_8c4 = 680.0f;
			field_8b4 = 30.0f;
		}
		else if (field_874 == 1)
		{
			field_8c4 = 640.0f;
			field_8b4 = 20.0f;
		}
		else
		{
			field_8c4 = 480.0f;
			field_8b4 = 15.0f;
		}
		break;
	case 1:
		field_8c4 = 390.0f;
		break;
	case 2:
		field_8c4 = 330.0f;
		break;
	case 3:
		field_8c4 = 300.0f;
		break;
	case 4:
		field_8c4 = 270.0f;
		break;
	case 5:
		field_8c4 = 240.0f;
		break;
	case 6:
		field_8c4 = 210.0f;
		break;
	case 7:
		field_8c4 = 960.0f;
		field_8b4 = 0.0f;
		field_8b8 = 0.0f;
		break;
	case 8:
		field_8b4 = 0.0f;
		field_8b8 = 0.0f;
		field_8c4 = 0.0f;
		break;
	}
	field_a40 = aKind;
}

#include "unsorted/fn_00419be0_owner.h"
// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x00419bd3
void fn_00419be0_owner::fn_00419bd3(int aValue)
{
	m_a08 = aValue;
}

// FUNCTION: STARFLEETOP 0x00419be0
int fn_00419be0_owner::fn_00419be0()
{
	return m_a08;
}

#include "unsorted/tETrait_DoomsdayMouth.h"

int fn_0040fe6c(const char *name);

// HYPOTHESIS: a tEntityShip member, by the member at 0x870 it sets; for kind 15 it gives the ship
// the doomsday mouth trait.
// FUNCTION: STARFLEETOP 0x00419be7
void tEntityShip::fn_00419be7(int aKind)
{
	field_870 = aKind;
	if (aKind == 15)
	{
		tETrait_DoomsdayMouth *trait = (tETrait_DoomsdayMouth *)fn_0040fe6c("tETrait_DoomsdayMouth");
		if (trait)
		{
			tPoint3 point(55.0f, 0.0f, 0.0f);
			trait->vfunction5(1, &point, 0);
			vfunction19((class tETrait *)trait);
		}
	}
}

tObject_00416d41_ad4 *fn_00448e4b(tEntityShip *aShip, int aValue);

// HYPOTHESIS: a tEntityShip member; on a change from a nonzero value at 0x874, a ship that
// 0x00419c87 accepts gets a new object at 0xad4.
// FUNCTION: STARFLEETOP 0x00419c3e
void tEntityShip::fn_00419c3e(int aValue)
{
	int old = field_874;
	field_874 = aValue;
	if (old && fn_00419c87())
	{
		if (field_ad4)
			::operator delete(field_ad4);
		field_ad4 = fn_00448e4b(this, 1);
	}
}

// FUNCTION: STARFLEETOP 0x00419c87
bool tEntityShip::fn_00419c87()
{
	if ((field_870 == 0x16 || field_870 == 0x17) && field_874 != 1)
		return true;
	return false;
}

// HYPOTHESIS: a tEntityShip member, by the members it reads.
// FUNCTION: STARFLEETOP 0x00419ca5
bool tEntityShip::fn_00419ca5()
{
	if (field_870 == 0x16 || field_870 == 0x17 || field_874 == 1)
		return true;
	return false;
}

#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;

// FUNCTION: STARFLEETOP 0x00419cc4
void tEntityShip::vfunction25(tID aID)
{
	if (field_870 == 0x18 || field_870 == 0x1a || field_870 == 0x1b)
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24(g_008e1060.mFindID(aID));
		if (entity)
		{
			g_0084b47c->vfunction7(0x4c, fID);
			unsigned seed = ((g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet()) & 0x7fffffff;
			tID id = fID;
			entity->vfunction27(id, g_008e1060.fn_004245e1(entity, this), 200, seed, 0);
		}
	}
}

#include <string.h>

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern char g_0083d19c[];

// HYPOTHESIS: the class of the object at 0x14 declares only its destructor; the byte at 0x5c is
// reached by offset.
// FUNCTION: STARFLEETOP 0x00419d71
void tEntityShip::fn_00419d71(char aFlag)
{
	if (fField14)
		((char *)fField14)[0x5c] = aFlag;
}

// HYPOTHESIS: a tEntityShip member, by the string at 0x87d it sets; a name with the two-character
// prefix at 0x0083d19c loses a trailing digit.
// FUNCTION: STARFLEETOP 0x00419d82
void tEntityShip::fn_00419d82(const char *aName)
{
	strcpy(field_87d, aName);
	if (strncmp(field_87d, g_0083d19c, 2) == 0)
	{
		int last = strlen(field_87d) - 1;
		if (field_87d[last] >= '0' && field_87d[last] <= '9')
			field_87d[last] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00419dd2
tMatrix *tEntityShip::vfunction28(bool aValue)
{
	field_9c4 = *fn_00413b34(aValue);
	field_9c4.mRotZ(field_92e);
	field_9c4.mRotX(field_92a);
	field_9c4.mMult(field_980);
	field_9c4.mPostTranslate(field_0xe6.x, field_0xe6.y, field_0xe6.z);
	return &field_9c4;
}

#include "unsorted/fn_00510a85_object.h"

// HYPOTHESIS: a tEntityShip member; for the player's own ship it queues the voice message given.
// FUNCTION: STARFLEETOP 0x00419e4a
void tEntityShip::fn_00419e4a(int param_1)
{
	if (!fField5C && this == g_008e1060.mGetPlayersControledEntity() && !(field_a8c && param_1 == 0x17))
		g_p0096d5d8->fn_00510a85(param_1);
}

#include "unsorted/tNetControl.h"

// HYPOTHESIS: a tEntityShip member, by its callers and the flags at 0xad9 to 0xadc; the symbol
// table's name for the address is a destructor of the message it sends. As the value slot 23
// returns falls past each of four levels, it sends one message for that level to the player
// controlling the entity given, and marks that level and those above it as done.
// FUNCTION: STARFLEETOP 0x00419e84
void tEntityShip::fn_00419e84(int aID)
{
	if (aID == -1)
		return;
	int player = g_008e1060.fn_0042370f(aID);
	if (player == -1)
		return;

	float level = vfunction24();
	if (level <= 0.88f && level > 0.65f && !field_ad9)
	{
		field_ad9 = true;
		tNetMsg_kSendVoice msg;
		msg.field_4 = aID;
		msg.field_8 = 0x22;
		msg.field_c = 0;
		fn_00419e4a(0x1b);
		gNetControl.mQueueMsg(&msg, 0x67, player, msg.field_4, -1.0);
	}
	else if (level <= 0.65f && level > 0.5f && !field_ada)
	{
		field_ad9 = true;
		field_ada = true;
		tNetMsg_kSendVoice msg;
		msg.field_4 = aID;
		msg.field_8 = 0x23;
		msg.field_c = 0;
		fn_00419e4a(0x1c);
		gNetControl.mQueueMsg(&msg, 0x67, player, msg.field_4, -1.0);
	}
	else if (level <= 0.5f && level > 0.28f && !field_adb)
	{
		field_ad9 = true;
		field_ada = true;
		field_adb = true;
		tNetMsg_kSendVoice msg;
		msg.field_4 = aID;
		msg.field_8 = 0x24;
		msg.field_c = 0;
		fn_00419e4a(0x1d);
		gNetControl.mQueueMsg(&msg, 0x67, player, msg.field_4, -1.0);
	}
	else if (level <= 0.28f && !field_adc)
	{
		field_ad9 = true;
		field_ada = true;
		field_adb = true;
		field_adc = true;
		tNetMsg_kSendVoice msg;
		msg.field_4 = aID;
		msg.field_8 = 0x25;
		msg.field_c = 0;
		fn_00419e4a(0x1e);
		gNetControl.mQueueMsg(&msg, 0x67, player, msg.field_4, -1.0);
	}
}
