// Unit:      unsorted/fn_0052C000.cpp
// Functions: 0x0052c03b to 0x0052cf9c, 35 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define tObject_0096ed60_fn_0052d40e 1	// the texts 0x0052d40e takes from itself, see tObject_0096ed60.h
#define tObject_0096ed60_fn_0052b327 1	// expose fn_0052c692 as in fn_0052B000.cpp
struct tNetMsg_Header;
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tShipSystemsInfo.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: tObject_0096ed60.h places none of the object's members, so these accessors read
// them by offset: a count at +0x324, entries of 0x28 bytes from +0x194, and the ints at +0x188,
// +0x18c and +0x190.

#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0052e64c_owner.h"
#include "unsorted/fn_0052dadd_owner.h"
#include "unsorted/fn_0052e3a5_owner.h"
#include "unsorted/fn_0052e645_owner.h"
#include "unsorted/tObject_0090be60.h"

extern tObject_0090be60 *gObject_0090be60;

// FUNCTION: STARFLEETOP 0x0052c03b
bool tObject_0096ed60::fn_0052c03b(C_0052ccf9 *aRecord)
{
	if (!*(int32 *)((char *)this + 0x48))
	{
		return false;
	}

	((fn_00426e9b_Class *)gObject_0090be60)->fn_00426ed2();
	*(int32 *)((char *)aRecord + 0x400) = 0;
	*(int32 *)((char *)aRecord + 0x14ec) = -1;
	aRecord->m_14f4 = -1;
	(*(fn_0052e64c_owner **)((char *)this + 0x48))->fn_0052e64c((fn_0052e64c_elem *)aRecord);
	(*(fn_0052e64c_owner **)((char *)this + 0x48))->fn_0052ec40((fn_0052e64c_elem *)aRecord);
	(*(C_0052ccf9 **)((char *)this + 0x54))->fn_0052c08f(aRecord);
	return true;
}

#include "unsorted/tSetupScript.h"

// HYPOTHESIS: the record is the class of tSetupScript's members (0x005297a0 builds it) under a
// second name, and this is its memberwise assignment, likely the one the compiler writes.
// MATCH-ONLY: written out, because 0x0052c03b calls it by this name; a plain assignment of the
// record here only calls the compiler's own copy of this code.
// FUNCTION: STARFLEETOP 0x0052c08f
C_0052ccf9 &C_0052ccf9::fn_0052c08f(C_0052ccf9 *aRecord)
{
	int i;

	// MATCH-ONLY: cast in place; through two local pointers VC6 swaps base and index in four
	// addresses.
#define TO		((fn_0052b2d1_Member *)this)
#define FROM	((const fn_0052b2d1_Member *)aRecord)
	TO->m_0 = FROM->m_0;
	TO->m_10 = FROM->m_10;
	TO->m_14 = FROM->m_14;
	TO->m_18 = FROM->m_18;
	TO->m_1c = FROM->m_1c;
	TO->m_20 = FROM->m_20;
	TO->m_24 = FROM->m_24;
	TO->m_28 = FROM->m_28;
	for (i = 0; i < 26; i++)
		TO->m_2c[i] = FROM->m_2c[i];
	for (i = 0; i < 26; i++)
		TO->m_94[i] = FROM->m_94[i];
	TO->m_fc = FROM->m_fc;
	TO->m_100 = FROM->m_100;
	TO->m_104 = FROM->m_104;
	TO->m_108 = FROM->m_108;
	TO->m_10c = FROM->m_10c;
	for (i = 0; i < 3; i++)
		TO->m_110[i] = FROM->m_110[i];
	for (i = 0; i < 3; i++)
		TO->m_11c[i] = FROM->m_11c[i];
	TO->m_1f4 = FROM->m_1f4;
	for (i = 0; i < 11; i++)
		TO->m_1f8[i] = FROM->m_1f8[i];
	TO->m_224 = FROM->m_224;
	for (i = 0; i < 20; i++)
		TO->m_228[i] = FROM->m_228[i];
	TO->m_3b8 = FROM->m_3b8;
	TO->m_3bc = FROM->m_3bc;
	for (i = 0; i < 16; i++)
		TO->m_3c0[i] = FROM->m_3c0[i];
	TO->m_400 = FROM->m_400;
	for (i = 0; i < 60; i++)
		TO->m_404[i] = FROM->m_404[i];
	TO->m_14e4 = FROM->m_14e4;
	TO->m_14e8 = FROM->m_14e8;
	TO->m_14ec = FROM->m_14ec;
	TO->m_14f0 = FROM->m_14f0;
	TO->m_14f4 = FROM->m_14f4;
	TO->m_14f8 = FROM->m_14f8;
	TO->m_1508 = FROM->m_1508;
	TO->m_1518 = FROM->m_1518;
	TO->m_151c = FROM->m_151c;
	TO->m_1520 = FROM->m_1520;
	TO->m_1524 = FROM->m_1524;
#undef FROM
#undef TO
	return *this;
}

#include <stdio.h>
#include <vector>
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0045d459_Object.h"
#include "unsorted/fn_0052db00_owner.h"
#include "unsorted/fn_0052dbb6_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0092deb4.h"

extern fn_0045d459_Object g_0090bed8;
extern double g_0090bef0;
extern tEntityMgr g_008e1060;
int fn_0046abb9();
char *fn_0046abf2();

// HYPOTHESIS: an entry of the vector at +0x34: a flag, a 12-byte key, the clock the entry runs on
// (0 for 0x0045d50a, 1 for the one at 0x0090bef0) and the time it ends; 0x18 bytes in all.
struct fn_0052c36b_entry
{
	char				m_0;
	fn_0052dadd_owner	m_4;
	int					m_10;
	float				m_14;
};

// MATCH-ONLY: 0x0052db00 takes a float last; its claimed declaration says int, and the cast of the
// member keeps that symbol.
typedef void (fn_0052db00_owner::*fn_0052c2d2_set)(fn_0052db00_elem, int, float);

// FUNCTION: STARFLEETOP 0x0052c2bc
bool tObject_0096ed60::fn_0052c2bc()
{
	m_44 = true;
	if (m_48)
	{
		m_48->fn_0052ecdf();
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0052c2d2
void tObject_0096ed60::fn_0052c2d2(fn_0052dadd_owner aKey, int aClock, float aTime)
{
	double time = aTime;

	if (m_a8)
	{
		if (aClock == 0)
		{
			time += g_0090bed8.fn_0045d50a();
		}
		else if (aClock == 1)
		{
			double now = g_0090bef0;
			time += now;
		}
	}

	fn_0052db00_owner *entry;
	for (entry = (fn_0052db00_owner *)m_34.begin(); entry != (fn_0052db00_owner *)m_34.end(); ++entry)
	{
		if (!entry->m_0)
		{
			break;
		}
	}

	if (entry == (fn_0052db00_owner *)m_34.end())
	{
		fn_0052db00_owner added;
		(added.*(fn_0052c2d2_set)&fn_0052db00_owner::fn_0052db00)(*(fn_0052db00_elem *)&aKey, aClock, time);
		((fn_0052dbb6_owner *)&m_34)->fn_0052dbb6((int)&added);
	}
	else
	{
		(entry->*(fn_0052c2d2_set)&fn_0052db00_owner::fn_0052db00)(*(fn_0052db00_elem *)&aKey, aClock, time);
	}
}

// FUNCTION: STARFLEETOP 0x0052c36b
void tObject_0096ed60::fn_0052c36b(fn_0052dadd_owner aKey)
{
	for (fn_0052c36b_entry *entry = *(fn_0052c36b_entry **)((char *)this + 0x38);
		entry != *(fn_0052c36b_entry **)((char *)this + 0x3c); ++entry)
	{
		if (entry->m_4.fn_0052dadd(&aKey))
		{
			entry->m_0 = 0;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0052c39f
int tObject_0096ed60::fn_0052c39f()
{
	if (m_48)
	{
		return ((fn_0052e645_owner *)m_48)->fn_0052e645();
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0052c3ae
void tObject_0096ed60::fn_0052c3ae()
{
	double time0 = g_0090bed8.fn_0045d50a();
	double time1 = g_0090bef0;
	std::vector<fn_0052c36b_entry> &entries = *(std::vector<fn_0052c36b_entry> *)&m_34;

	if (!m_a8)
	{
		m_a8 = true;
		for (std::vector<fn_0052c36b_entry>::iterator it = entries.begin(); it != entries.end(); ++it)
		{
			if (it->m_10 == 0)
			{
				it->m_14 += time0;
			}
			else if (it->m_10 == 1)
			{
				it->m_14 += time1;
			}
		}
	}

	for (unsigned int i = 0; i < ((std::vector<fn_0052c36b_entry> &)m_34).size(); i++)
	{
		fn_0052c36b_entry *entry = &((std::vector<fn_0052c36b_entry> &)m_34)[i];
		if (entry->m_0)
		{
			if ((entry->m_10 == 0 && entry->m_14 <= time0) || (entry->m_10 == 1 && entry->m_14 <= time1))
			{
				entry->m_0 = 0;
				fn_0052c7cc((int32)0x20, (int32)entry->m_4.m_0, (int32)entry->m_4.m_4,
					(int32)entry->m_4.m_8, (int32)0, (int32)0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
	}
}

// HYPOTHESIS: the message 0x0052c48f takes; only the members it reads are placed.
struct fn_0052c48f_message
{
	char	m_00[0x08];
	int32	m_08;			// the id of the officer's entry
	char	m_0c[0x18 - 0x0c];
	int32	m_18;			// 1 sets a text, any other value clears one
	int32	m_1c;			// the text's value, or -1
	int32	m_20;			// the text's index, or -1
	int32	m_24;			// set to show the officer's panel
	char	m_28[0x40 - 0x28];
	tString	m_40;
};

// FUNCTION: STARFLEETOP 0x0052c48f
void tObject_0096ed60::fn_0052c48f(fn_0052c48f_message *aMessage)
{
	for (unsigned int i = 0; i < (unsigned int)gObject_0092deb4->vfunction9(); i++)
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(gObject_0092deb4->vfunction13(i));
		if (ship)
		{
			tCommunicationsOfficerSystem *officer = ship->field_ad4->vfunction80();
			if (officer)
			{
				if (aMessage->m_18 == 1)
				{
					officer->fn_0043b0b6(aMessage->m_20, aMessage->m_08, aMessage->m_1c, aMessage->m_40);
				}
				else if (aMessage->m_1c == -1 && aMessage->m_20 == -1)
				{
					officer->fn_0043b14b(aMessage->m_08);
				}
				else
				{
					officer->fn_0043b17f(aMessage->m_20, aMessage->m_08, aMessage->m_1c);
				}
			}
		}
	}

	if (aMessage->m_24)
	{
		tEntityShip *player = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
		if (player)
		{
			((tObject_0042496f *)player)->fn_004168ff(aMessage->m_08);
			if (player->field_ad4->vfunction80())
			{
				char panel[80];
				char button[80];
				sprintf(panel, "tactical%s", fn_0046abf2());
				sprintf(button, "officerbutton%d", fn_0046abb9());

				if (fn_004d3564(panel, button, 6) == -1)
				{
					fn_004d3564(panel, "officerbutton800", 6);
				}
				c_0046aa10_message msg;
				msg.id = 0x10118;
				fn_0046aa2b(&msg);
			}
		}
	}
}

// HYPOTHESIS: per player, a ready flag from +0xa9; +0x44 stops the message.
// FUNCTION: STARFLEETOP 0x0052c5e6
void tObject_0096ed60::fn_0052c5e6(int aPlayer)
{
	if (gNetControl.fn_004317c3())
	{
		*((char *)this + aPlayer + 0xa9) = 1;
		for (int i = 0; i < 20; i++)
		{
			if (*((char *)this + i + 0xbd) && !*((char *)this + i + 0xa9))
			{
				return;
			}
		}
		if (!*((char *)this + 0x44))
		{
			gNetControl.mQueueMsg(0, 0x44, -1, -1.0);
		}
	}
}

// HYPOTHESIS: the same team object as the call to 0x00426ed2 above.
// FUNCTION: STARFLEETOP 0x0052c643
void fn_0052c643()
{
	((fn_00426e9b_Class *)gObject_0090be60)->fn_00426ec0();
}

// HYPOTHESIS: per team, two flag bytes from +0xbd and +0xd1 and the race as an int from +0xe8.
// FUNCTION: STARFLEETOP 0x0052c64e
void tObject_0096ed60::fn_0052c64e(int32 aTeam, int32 aRace)
{
	*((char *)this + aTeam + 0xbd) = 1;
	*((char *)this + aTeam + 0xd1) = 0;
	*(int32 *)((char *)this + 0xe8 + aTeam * 4) = aRace;
}

// HYPOTHESIS: 0x0052c64e with the second flag set instead of cleared.
// FUNCTION: STARFLEETOP 0x0052c670
void tObject_0096ed60::fn_0052c670(int32 aTeam, int32 aRace)
{
	*((char *)this + aTeam + 0xbd) = 1;
	*((char *)this + aTeam + 0xd1) = 1;
	*(int32 *)((char *)this + 0xe8 + aTeam * 4) = aRace;
}

#include "unsorted/fn_00531079_owner.h"

// FUNCTION: STARFLEETOP 0x0052c692
void tObject_0096ed60::fn_0052c692()
{
	fn_00531079_owner *script = (fn_00531079_owner *)m_48;
	if (script)
		script->fn_00531079();
}

// FUNCTION: STARFLEETOP 0x0052c69f
void tObject_0096ed60::fn_0052c69f()
{
	if (m_48)
	{
		((fn_00531079_owner *)m_48)->fn_00531088();
	}
}

// MATCH-ONLY: 0x0053108f hands on the byte its interface returns. Its claimed declaration returns
// nothing, and the cast of the member keeps that symbol.
typedef bool (fn_00531079_owner::*fn_0052c6ac_call)(int, int, int, int);

// HYPOTHESIS: passes four values to the mission script; false when there is none.
// FUNCTION: STARFLEETOP 0x0052c6ac
bool tObject_0096ed60::fn_0052c6ac(int a1, int a2, int a3, int a4)
{
	fn_00531079_owner *script = *(fn_00531079_owner **)((char *)this + 0x48);
	return script ? (script->*(fn_0052c6ac_call)&fn_00531079_owner::fn_0053108f)(a1, a2, a3, a4)
		: false;
}

// HYPOTHESIS: the three actions tested are iNotifyEvents values; 0x3b is the command that
// carries the event.
// FUNCTION: STARFLEETOP 0x0052c6cf
void tObject_0096ed60::fn_0052c6cf(int32 aTeam, int32 aShipID, int32 aAction, int32 aInt0,
	int32 aInt1, int32 aInt2, int32 aInt3, int32 aInt4, float aFloat0, float aFloat1,
	float aFloat2, float aFloat3, float aFloat4)
{
	tShipSystemsInfo info;

	info.fTeam = (eTeamID)aTeam;
	info.fShipEntityID = aShipID;
	info.fAction = (iNotifyEvents)aAction;
	info.fInt32[0] = aInt0;
	info.fInt32[1] = aInt1;
	info.fInt32[2] = aInt2;
	info.fInt32[3] = aInt3;
	info.fInt32[4] = aInt4;
	info.fFloat[0] = aFloat0;
	info.fFloat[1] = aFloat1;
	info.fFloat[2] = aFloat2;
	info.fFloat[3] = aFloat3;
	info.fFloat[4] = aFloat4;

	if (info.fAction == 1 || info.fAction == 0x20)
	{
		fn_0052c8c8(&info);
	}

	if (info.fAction == 0x100000)
	{
		gNetControl.mQueueMsg(&info, 0x3b, gNetControl.fn_004324ab(), -1, -1.0);
	}
	else if (info.fAction != 0x20)
	{
		gNetControl.mQueueMsg(&info, 0x3b, -1, -1.0);
	}
}

// HYPOTHESIS: 0x0052c6cf for an event with no ship (-1) and team 0x14.
// FUNCTION: STARFLEETOP 0x0052c7cc
void tObject_0096ed60::fn_0052c7cc(int32 aAction, int32 aInt0, int32 aInt1, int32 aInt2,
	int32 aInt3, int32 aInt4, float aFloat0, float aFloat1, float aFloat2, float aFloat3,
	float aFloat4)
{
	tShipSystemsInfo info;

	info.fTeam = (eTeamID)0x14;
	info.fShipEntityID = -1;
	info.fAction = (iNotifyEvents)aAction;
	info.fInt32[0] = aInt0;
	info.fInt32[1] = aInt1;
	info.fInt32[2] = aInt2;
	info.fInt32[3] = aInt3;
	info.fInt32[4] = aInt4;
	info.fFloat[0] = aFloat0;
	info.fFloat[1] = aFloat1;
	info.fFloat[2] = aFloat2;
	info.fFloat[3] = aFloat3;
	info.fFloat[4] = aFloat4;

	if (info.fAction == 1 || info.fAction == 0x20)
	{
		fn_0052c8c8(&info);
	}

	if (info.fAction == 0x100000)
	{
		gNetControl.mQueueMsg(&info, 0x3b, gNetControl.fn_004324ab(), -1, -1.0);
	}
	else if (info.fAction != 0x20)
	{
		gNetControl.mQueueMsg(&info, 0x3b, -1, -1.0);
	}
}

// HYPOTHESIS: a dword at 0x0090b670 compared with 2; a guard on the object at +0x48, and the
// record pointer is at +0x54.
extern int32 gValue_0090b670;

#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00531079_owner.h"
#include "unsorted/fn_0084b47c_object.h"

extern fn_0040a621_List g_008949a0;
// MATCH-ONLY: unsorted/tIndividualShipSystem.h declares this pointer with a second class for the same
// object, whose slot names differ; 0x0052c995 below uses the names of this one.
#define g_0084b47c ((fn_0084b47c_object *)g_0084b47c)

// FUNCTION: STARFLEETOP 0x0052c8c8
void tObject_0096ed60::fn_0052c8c8(tShipSystemsInfo *aInfo)
{
	if (gValue_0090b670 != 2 && *(int32 *)((char *)this + 0x48))
	{
		(*(fn_00531079_owner **)((char *)this + 0x48))->fn_005310a9((int)aInfo);
	}
}

// HYPOTHESIS: hands a value to the mission script, under the guards of 0x0052c8c8; what the value
// is, is not known.
// FUNCTION: STARFLEETOP 0x0052c8e4
void tObject_0096ed60::fn_0052c8e4(int a1)
{
	if (gValue_0090b670 != 2 && *(int32 *)((char *)this + 0x48))
	{
		(*(fn_00531079_owner **)((char *)this + 0x48))->fn_00531334(a1);
	}
}

// HYPOTHESIS: a ship as 0x0052c900 reads it: its team and the name of its class.
struct fn_0052c900_ship
{
	int32		m_00;
	std::string	m_04;
};

// HYPOTHESIS: the sums by team are at +0x138.
// FUNCTION: STARFLEETOP 0x0052c900
void tObject_0096ed60::fn_0052c900(fn_0052c900_ship *aShip)
{
	if (gValue_0090b670 != 2 && *(int32 *)((char *)this + 0x48))
	{
		tShipSpecs specs;
		if (g_008949a0.dc_FindShipSpecs(aShip->m_04.c_str(), &specs))
		{
			((int32 *)((char *)this + 0x138))[aShip->m_00] += specs.m_5dc;
			(*(fn_00531079_owner **)((char *)this + 0x48))->fn_00531342((int)aShip);
		}
	}
}

// HYPOTHESIS: the result is the flags at +0x328.
// FUNCTION: STARFLEETOP 0x0052c995
void tObject_0096ed60::fn_0052c995()
{
	c_0046aa10_message msg;
	int music;
	C_0052ccf9 *&record = *(C_0052ccf9 **)((char *)this + 0x54);
	int value = record->m_14f4;

	record->m_3bc = *(int *)((char *)this + 0x328);
	int result = *(int *)((char *)this + 0x328);
	if (result & 0x70000)
	{
		record->m_3bc &= 0x7fffffff;
		if (record->m_1c == 0 || record->m_1c == 1)
			msg.id = 0x207;
		else
			msg.id = 0x206;
		msg.m_04 = 8;
		if (value >= 0)
			msg.m_04 = value;
		music = 0x1a;
	}
	else
	{
		msg.id = (result & (int)0x80000000) ? 0x207 : 0x206;
		msg.m_04 = 4;
		if (value >= 0)
			msg.m_04 = value;
		music = 0x1b;
	}
	fn_0046aa2b(&msg);
	g_0084b47c->vfunction19(music);
}

#include "unsorted/fn_00534950_object.h"

// HYPOTHESIS: the pointer at +0x50 is the owner of the ship-name lookup.
// FUNCTION: STARFLEETOP 0x0052ca48
int32 tObject_0096ed60::fn_0052ca48(char *aText)
{
	return (*(fn_00534950_object **)((char *)this + 0x50))->fn_00534d66(aText);
}

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/C_0052a2b5.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/fn_0058b4b8_owner.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tShip.h"

C_0060e11e *fn_0060e11e();
int fn_0060e124();
tMatchedMission *fn_005edc3b();
long __fastcall fn_005c7fb3(char* param_1);
extern int g_0087bfe4[];
extern fn_0058b434_owner* g_0096f0d4;

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value. Its claimed declaration spells the
// hidden result pointer out as a parameter, and VC6 copies the result once more when the call goes
// through a by-value member pointer; this object is the local the original builds in place.
class fn_0052ca57_mission
{
public:
	fn_0052ca57_mission(tMatchedMission *aMission)
	{
		reinterpret_cast<fn_00427145_Owner *>(aMission)->fn_00427145(reinterpret_cast<fn_00427145_Owner *>(this));
	}
	~fn_0052ca57_mission()
	{
		reinterpret_cast<tMatchedMission *>(this)->tMatchedMission::~tMatchedMission();
	}

	int32u		m_00[sizeof(tMatchedMission) / 4];
};

// HYPOTHESIS: a request for a ship as 0x0052ca57 reads it: three values for the ship's parameters,
// flag bits from 0x8000 to 0x800000 and the value 0x0058be95 takes second.
struct fn_0052ca57_request
{
	char		m_00[8];
	int32u		m_08;
	char		m_0c[0x3c - 0x0c];
	int32u		m_3c;
	char		m_40[0x48 - 0x40];
	int32u		m_48;
	int32u		m_4c;
	char		m_50[0x54 - 0x50];
	int32u		m_54;
};

// HYPOTHESIS: builds a ship for the request, with the clock set to the date of the kind of game for
// the time of the build, and hands back a string of the ship. It reads no object of its own, so it
// could also be a member of a class that is not known.
// HYPOTHESIS: not exact: the original keeps the constant 1 in esi and the value from +0x4c in edi,
// this build the other way round; every other instruction agrees.
// Tried, all the same as now: value4c as a long declared at the top, with and without a first value
// of 0; as a const long in a block of its own; `flags = 1` for the first flag; true for the last 1.
// Also: flags declared first, without the first value of value48 (the same registers, other slots);
// the flags from an inline function (the compiler calls it); no variables for script and turn
// (27.44%). The cases are in the original's order: its exception states count 0/1, 5, 2/6/7.
// FUNCTION: STARFLEETOP 0x0052ca57
void __stdcall fn_0052ca57(fn_0052ca57_request *aRequest, std::string &aResult)
{
	tMetaSpecLoader::tCreateShipParams params;
	tShip ship;
	int32u value48 = 0;		// MATCH-ONLY: the first value here sets the order of the stack slots
	int32u value54 = aRequest->m_54;
	value48 = aRequest->m_48;
	int32u value08 = aRequest->m_08;
	int32u flags = 0;

	if (aRequest->m_3c & 0x8000)
		flags |= 1;
	if (aRequest->m_3c & 0x10000)
		flags |= 2;
	if (aRequest->m_3c & 0x20000)
		flags |= 4;
	if (aRequest->m_3c & 0x40000)
		flags |= 0x10;
	if (aRequest->m_3c & 0x80000)
		flags |= 0x20;
	if (aRequest->m_3c & 0x100000)
		flags |= 0x40;
	if (aRequest->m_3c & 0x200000)
		flags |= 0x100;
	if (aRequest->m_3c & 0x400000)
		flags |= 0x200;
	if (aRequest->m_3c & 0x800000)
		flags |= 0x400;
	int32u value4c = aRequest->m_4c;

	tCurrentTime saved = ((fn_0058b4b8_owner *)g_0096f0d4)->fn_0058b4b8();
	C_0060e11e *script = fn_0060e11e();
	if (script)
	{
		switch (fn_0060e124())
		{
		case 0:
		case 1:
			{
				tMatchedMission *current = fn_005edc3b();
				if (current)
				{
					fn_0052ca57_mission mission(current);
					((fn_0058b4b8_owner *)g_0096f0d4)->fn_0058b484(((tMatchedMission *)&mission)->field_30);
				}
			}
			break;
		case 5:
			{
				int turn = g_0087bfe4[gObject_0090b730.fn_0060ca9e()];
				tCurrentTime time(turn, 1, 1, 0, 0, 7, 25, 100);
				((fn_0058b4b8_owner *)g_0096f0d4)->fn_0058b484(time);
			}
			break;
		case 2:
		case 6:
		case 7:
			{
				tCurrentTime time(fn_005c7fb3((char *)&gObject_0090b730), 1, 1, 0, 0, 7, 25, 100);
				((fn_0058b4b8_owner *)g_0096f0d4)->fn_0058b484(time);
			}
			break;
		}
	}
	params.fn_0058b394(0, value54, value48, value08, 0, flags);
	g_0096f0d4->fn_0058be95(ship, value4c, params, true);
	((fn_0058b4b8_owner *)g_0096f0d4)->fn_0058b484(saved);
	aResult = ship.fn_00546296();
}

// FUNCTION: STARFLEETOP 0x0052ccf9
C_0052ccf9 *tObject_0096ed60::fn_0052ccf9()
{
	if (gValue_0090b670 != 2 && *(int32 *)((char *)this + 0x48))
	{
		return *(C_0052ccf9 **)((char *)this + 0x54);
	}
	return 0;
}

#include "unsorted/fn_0052cd0f_owner.h"





















// FUNCTION: STARFLEETOP 0x0052cd0f
int fn_0052cd0f_owner::fn_0052cd0f(int a1)
{
	if (gValue_0090b670 != 2 && m_48) {
		return m_48->fn_005310b7(a1);
	}
	return 0;
}

#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tAccessPointer_0060422e.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/tCharacterCtlrS.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the mission's title: for the kinds 0 and 1 the string of the player's own team record,
// otherwise the string at +0x14 of the script.
// FUNCTION: STARFLEETOP 0x0052cd2f
tString &tObject_0096ed60::fn_0052cd2f()
{
	C_0060e11e *script = fn_0060e11e();
	tString title;

	if (script)
	{
		int team;
		C_0052a2b5 *record;
		switch (fn_0060e124())
		{
		case 0:
		case 1:
			team = (*gObject_0092deb4->fn_004d16b2()).FUN_0042ada1();
			record = script->fn_0052a2b5(team);
			if (record)
			{
				title = record->m_54.c_str();
			}
			break;
		default:
			tString name(*(std::string *)script->m_14);
			title = name;
			break;
		}
	}
	return *fn_0052ce67(&title);
}

// FUNCTION: STARFLEETOP 0x0052ce1a
int tObject_0096ed60::fn_0052ce1a()
{
	return *(int *)((char *)this + 0x324);
}

// FUNCTION: STARFLEETOP 0x0052ce21
int tObject_0096ed60::fn_0052ce21(int index)
{
	return (int)((char *)this + 0x194 + index * 0x28);
}

// FUNCTION: STARFLEETOP 0x0052ce32
int tObject_0096ed60::fn_0052ce32()
{
	return *(int *)((char *)this + 0x188);
}

// FUNCTION: STARFLEETOP 0x0052ce39
int tObject_0096ed60::fn_0052ce39()
{
	return *(int *)((char *)this + 0x18c);
}

// FUNCTION: STARFLEETOP 0x0052ce40
int tObject_0096ed60::fn_0052ce40()
{
	return *(int *)((char *)this + 0x190);
}

// FUNCTION: STARFLEETOP 0x0052ce47
bool fn_0052cd0f_owner::fn_0052ce47(int a1)
{
	if (gValue_0090b670 != 2 && m_48) {
		return m_48->fn_00531306(a1);
	}
	return false;
}

// HYPOTHESIS: copies the text into the string at +0x58, with each tag between square brackets
// replaced by the text 0x0052d40e gives for it.
// FUNCTION: STARFLEETOP 0x0052ce67
tString *tObject_0096ed60::fn_0052ce67(tString *aText)
{
	tString &result = *(tString *)((char *)this + 0x58);
	result = "";

	int length = aText->mStrLen();
	int pos = 0;
	while (pos < length)
	{
		int start = aText->find("[", pos);
		int end = aText->find("]", pos);
		if (start >= end)
		{
			result += aText->substr(pos, length - pos);
			break;
		}
		if (pos < start)
		{
			result += aText->substr(pos, start - pos);
		}
		start++;
		result += fn_0052d40e(aText->substr(start, end - start));
		pos = end + 1;
	}
	return &result;
}

#include "Common/Settings.h"
#include "unsorted/c_00692f60_Error.h"	// g_0083b344

tSettings *fn_0040c868();
extern char* g_0083e2ec[];

// HYPOTHESIS: the name of a race as an adjective; the cartels (8 to 15) have their own. It does not
// read this; 0x0052d40e calls it on itself.
// FUNCTION: STARFLEETOP 0x0052cf9c
tString tObject_0096ed60::fn_0052cf9c(int aRace)
{
	tString text;
	std::vector<std::string> names;

	fn_0040c868()->GetList("RaceNames/FullEmpireNames", &names, 0);
	if (names.size() > aRace)
	{
		text = g_0083e2ec[aRace];
	}
	else
	{
		text = g_0083b344;
	}

	switch (aRace)
	{
	case 8:
		text = "Orion";
		break;
	case 9:
		text = "Korgath";
		break;
	case 10:
		text = "Prime";
		break;
	case 11:
		text = "Tiger Heart";
		break;
	case 12:
		text = "Beast Raiders";
		break;
	case 13:
		text = "Syndicate";
		break;
	case 14:
		text = "Wylde Fire";
		break;
	case 15:
		text = "Camboro";
		break;
	}
	return tString(text.mCharStr(0));
}
