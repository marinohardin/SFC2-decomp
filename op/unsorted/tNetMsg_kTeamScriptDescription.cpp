// Unit:      unsorted/tNetMsg_kTeamScriptDescription.cpp
// Functions: 0x0045b97d to 0x0045bed7, 7 in op/UNITS.tsv

#include "unsorted/tCurrentTime.h"

#include "unsorted/tNetMsg_kTeamScriptDescription.h"
#include "unsorted/C_0052a2b5.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0052a2a7_owner.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/fn_004587a5_Object.h"
#include <stdlib.h>
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_0045beac_object.h"
#include "unsorted/fn_0045c8e3_vector.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tObject_0092deb4.h"
C_0060e11e *fn_0060e11e();
tMatchedMission *fn_005edc3b();

// HYPOTHESIS: queues one team description per team whose record has +0x1c clear. The symbol
// table takes it for the destructor from the vtable store of the inlined constructor, but it
// loops. It reads no this, yet 0x0045bed7 loads its own this for the call: a method.
// FUNCTION: STARFLEETOP 0x0045b97d
void fn_004587a5_Object::fn_0045b97d()
{
	C_0060e11e *teams = fn_0060e11e();
	int count = ((fn_0052a2a7_owner *)teams)->fn_0052a2a7();
	for (int i = 0; i < count; i++)
	{
		C_0052a2b5 *record = teams->fn_0052a2b5(i);
		if (record && record->m_1c == 0)
		{
			// HYPOTHESIS: 0x00426f1a returns the team's object; +0xe0 is its race.
			char *team = (char *)gObject_0090be60->fn_00426f1a(i);
			int race = -2;
			if (team)
				race = *(int *)(team + 0xe0);
			tNetMsg_kTeamScriptDescription msg;
			msg.fTeam = i;
			msg.fRace = race;
			msg.fHumanControlled = false;
			msg.fTeamTag = record->m_184;
			msg.fTeamActorID = record->m_188;
			gNetControl.mQueueMsg(&msg, tNetMsg::kTeamScriptDescription, -1, -1.0);
		}
	}
}

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value. Its claimed declaration spells the
// hidden result pointer out as a parameter, so the call goes through the by-value type.
typedef tMatchedMission (fn_00427145_Owner::*fn_0045ba1b_byValue)();

// HYPOTHESIS: the map's entries are the five fields in order.
// FUNCTION: STARFLEETOP 0x0045ba15
const tNetMsg::tMapItem *tNetMsg_kTeamScriptDescription::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kTeamScriptDescription, fTeam),
		MAKE_NMMI(tNetMsg_kTeamScriptDescription, fRace),
		MAKE_NMMI(tNetMsg_kTeamScriptDescription, fHumanControlled),
		MAKE_NMMI(tNetMsg_kTeamScriptDescription, fTeamActorID),
		MAKE_NMMI(tNetMsg_kTeamScriptDescription, fTeamTag),
		{	0, 0	}	// Terminator
	};
	return map;
}

// HYPOTHESIS: picks a race at random for a team of the script. The high word of the first argument is
// the kind of choice and the low word a team; the second is a mask of the races allowed. The kinds
// go by the race of that team in the mission, by its tensions with the others (friends or enemies)
// or by the mission's two races. A mission without that team gives any of the 18 races.
// FUNCTION: STARFLEETOP 0x0045ba1b
int fn_004587a5_Object::fn_0045ba1b( unsigned int aKind, unsigned int aMask )
{
	gObject_0092deb4->vfunction39();
	unsigned int team = aKind & 0xffff;
	unsigned int kind = aKind & 0xffff0000;
	bool first = false;
	bool second = false;
	int race = 26;
	tMatchedMission *current = fn_005edc3b();
	tMatchedMission mission;
	if (current)
	{
		mission = (reinterpret_cast<fn_00427145_Owner *>( current )->*reinterpret_cast<fn_0045ba1b_byValue>( &fn_00427145_Owner::fn_00427145 ))();
		for (std::vector< tPlayingTeamInfo >::iterator it = mission.field_9c.begin(); it != mission.field_9c.end(); ++it)
		{
			if (team == it->field_0x28)
			{
				if (it->field_0x4c == 2)
				{
					first = true;
					race = it->field_0x1c;
				}
				if (it->field_0x4c == 3)
				{
					second = true;
					race = it->field_0x1c;
				}
			}
		}
	}
	if (race == 26)
		return rand() % 18;

	unsigned int mask = 0;
	int i;
	for (i = 0; i < 18; i++)
		mask |= 1 << i;

	typedef std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension > tTensions;
	tTensions::iterator tension;
	if (kind == 0x10000)
		mask &= 1 << race;
	if (kind == 0x20000)
	{
		if (first)
		{
			for (tension = mission.field_b4.field_0x10.begin(); tension != mission.field_b4.field_0x10.end(); ++tension)
			{
				if ((int)tension->field_0xc >= 0 && (int)tension->field_0xc < 18 && (tension->field_0x14 < 0.5 || tension->field_0x14 > 1.0))
					mask &= ~(1 << tension->field_0xc);
			}
		}
		if (second)
		{
			for (tension = mission.field_d4.field_0x10.begin(); tension != mission.field_d4.field_0x10.end(); ++tension)
			{
				if ((int)tension->field_0xc >= 0 && (int)tension->field_0xc < 18 && (tension->field_0x14 < 0.5 || tension->field_0x14 > 1.0))
					mask &= ~(1 << tension->field_0xc);
			}
		}
	}
	if (kind == 0x30000)
		mask &= 1 << mission.field_ac;
	if (kind == 0x40000)
	{
		if (first)
		{
			for (tension = mission.field_b4.field_0x10.begin(); tension != mission.field_b4.field_0x10.end(); ++tension)
			{
				if ((int)tension->field_0xc >= 0 && (int)tension->field_0xc < 18 && (tension->field_0x14 < 0.0 || tension->field_0x14 > 0.25))
					mask &= ~(1 << tension->field_0xc);
			}
		}
		if (second)
		{
			for (tension = mission.field_d4.field_0x10.begin(); tension != mission.field_d4.field_0x10.end(); ++tension)
			{
				if ((int)tension->field_0xc >= 0 && (int)tension->field_0xc < 18 && (tension->field_0x14 < 0.0 || tension->field_0x14 > 0.25))
					mask &= ~(1 << tension->field_0xc);
			}
		}
	}
	if (kind == 0x50000)
		mask &= 1 << mission.field_b0;
	if (kind == 0x70000)
		mask &= ~(1 << race);

	unsigned int allowed = mask;
	if (mask & aMask)
	{
		allowed = mask & aMask;
		if (allowed == 0)
			allowed = mask;
	}

	i = rand() % 18;
	if (allowed)
	{
		while (!(allowed & (1 << i)))
			i = rand() % 18;
	}
	return i;
}

// MATCH-ONLY: the implicit memberwise assignment, written out: the assignments of the vectors are
// claimed on placeholder classes, which the casts name.
// FUNCTION: STARFLEETOP 0x0045bd12
tMatchedMission& tMatchedMission::operator=( const tMatchedMission& other )
{
	fObjectID = other.fObjectID;
	fObjectVersion = other.fObjectVersion;
	field_0c = other.field_0c;
	field_1c = other.field_1c;
	field_2c = other.field_2c;
	field_30 = other.field_30;
	field_60 = other.field_60;
	field_74 = other.field_74;
	field_84 = other.field_84;
	((fn_0045c8e3_vector *)&field_9c)->fn_0045c8e3( *(const fn_0045c8e3_vector *)&other.field_9c );
	field_ac = other.field_ac;
	field_b0 = other.field_b0;
	*(fn_0045beac_object *)&field_b4 = *(const fn_0045beac_object *)&other.field_b4;
	*(fn_0045beac_object *)&field_d4 = *(const fn_0045beac_object *)&other.field_d4;
	field_f4 = other.field_f4;
	field_f8 = other.field_f8;
	field_fc = other.field_fc;
	field_10c = other.field_10c;
	field_11c = other.field_11c;
	field_12c = other.field_12c;
	field_130 = other.field_130;
	return *this;
}

// HYPOTHESIS: the compiler's implicit memberwise assignment, written out.
// FUNCTION: STARFLEETOP 0x0045be62
tCurrentTime& tCurrentTime::operator=( const tCurrentTime& other )
{
	fObjectID = other.fObjectID;
	fObjectVersion = other.fObjectVersion;
	fField0c = other.fField0c;
	fField10 = other.fField10;
	fField14 = other.fField14;
	fField18 = other.fField18;
	fField1c = other.fField1c;
	for ( int i = 0; i < 4; i++ )
		fField20.fWord[i] = other.fField20.fWord[i];
	return *this;
}

#include "unsorted/fn_0045beac_object.h"

// MATCH-ONLY: the member's assignment is the library's, for the vector of tensions (0x0045c707);
// inline, so that the assignment below calls that instance by its own name.
inline void fn_0045c707_object::fn_0045c707( const fn_0045c707_object& other )
{
	typedef std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension > tTensions;
	*(tTensions *)this = *(const tTensions *)&other;
}












// FUNCTION: STARFLEETOP 0x0045beac
fn_0045beac_object& fn_0045beac_object::operator=( const fn_0045beac_object& other )
{
	fField04 = other.fField04;
	fField08 = other.fField08;
	fField0c = other.fField0c;
	fField10.fn_0045c707( other.fField10 );
	return *this;
}

#include <string>

#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/tEntity.h"
#include "unsorted/tNetMsg_kSelectMap.h"
#include "unsorted/tNetMsg_kShipScriptDescription.h"
#include "unsorted/tNetMsg_kTeamReady.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tState_Multiplayer.h"

extern fn_0045849e_Object g_0090b670;
extern fn_00534f60_owner g_00c2f468;

tGameState *fn_0046a59a();
bool fn_0046a62d(char *param_1);
void fn_0046a741();
long __fastcall fn_005e8efa( void* self );
// HYPOTHESIS: turns the int at +0x88 of the object 0x0060e11e returns into the byte 0x00431159 takes.
unsigned char fn_0045b962( int a );
// HYPOTHESIS: returns a kind; 0, 1 and 4 are tested here.
int fn_0060e124();

// HYPOTHESIS: handles a tNetMsg_kSelectMap: loads the script it names, then sends this player's
// team, ships and a ready message to the others. The symbol table takes it for a message's
// destructor, from the vtable stores of the inlined constructors.
// FUNCTION: STARFLEETOP 0x0045bed7
void fn_004587a5_Object::fn_0045bed7( const unsigned char *aBuffer, unsigned long aSize )
{
	tNetMsg_kSelectMap msg;
	msg.mStreamFrom(aBuffer);
	if (gNetControl.fn_004317c3())
	{
		g_00c2f468.fn_005352b7(0, 1);
	}
	else
	{
		m10[0] = 0;
		tGameState *state = fn_0046a59a();
		tState_Namespace_Multiplayer::tState_Multiplayer *multiplayer = dynamic_cast<tState_Namespace_Multiplayer::tState_Multiplayer *>(state);
		if (multiplayer)
		{
			int count = gObject_0092deb4->vfunction9();
			for (int i = 0; i < count; i++)
				gObject_0092deb4->vfunction10(fn_005e8efa(&gObject_008e1060) + i, i, 1);
		}
		g_00c2f468.fn_005352b7(0, 0);
		C_0060e11e *script = fn_0060e11e();
		gNetControl.fn_004343b4(((std::string *)script->m_04)->c_str(), "DefaultMap",script->m_44);
		if (g_0090b670.m00 == 1)
		{
			unsigned long size = aSize;
			g_0090b670.fn_00458687(&size, (char *)aBuffer);
		}
	}
	fn_0045b7ad(msg.field_10.mCharStr());
	fn_0045a580();
	gNetControl.fn_00433f3e();

	C_0060e11e *teams = fn_0060e11e();
	int team = gObject_0092deb4->vfunction33();
	c_0043127f_node *node = gNetControl.fn_004314f5(gObject_0092deb4->vfunction58());
	gNetControl.fn_00431159(fn_0045b962(teams->m_88));
	C_0052a2b5 *record = teams->fn_0052a2b5(team);

	tNetMsg_kTeamScriptDescription teamMsg;
	teamMsg.fHumanControlled = true;
	teamMsg.fTeam = team;
	teamMsg.fRace = gObject_0092deb4->vfunction39();
	teamMsg.fTeamTag = record->m_184;
	if (node)
		teamMsg.fTeamActorID = node->field_74;
	else
		teamMsg.fTeamActorID = 0;
	if (record->m_188 != -1)
		teamMsg.fTeamActorID = record->m_188;
	if (gNetControl.fn_004317c3())
		fn_0045b97d();
	else
		m10[0] = 0;
	gNetControl.mQueueMsg(&teamMsg, tNetMsg::kTeamScriptDescription, -1, -1.0);

	for (unsigned int i = 0; i < gObject_0092deb4->vfunction9(); i++)
	{
		tNetMsg_kShipScriptDescription shipMsg;
		char *name = gObject_0092deb4->vfunction19(i);
		shipMsg.fTeamID = team;
		shipMsg.fClassName = name;
		shipMsg.fClassType = gObject_0096ed60.fn_0052ca48(name);
		shipMsg.fCustomName = gObject_0092deb4->vfunction21(i)->mCharStr();
		shipMsg.fMetaDatabaseID = gObject_0092deb4->vfunction25(i);
		gNetControl.mQueueMsg(&shipMsg, tNetMsg::kShipScriptDescription, -1, -1.0);
	}

	int kind = fn_0060e124();
	if (kind == 0 || kind == 1 || kind == 4)
	{
		gObject_0092deb4->vfunction8(0);
		gObject_0092deb4->vfunction86();
	}

	tNetMsg_kTeamReady readyMsg;
	readyMsg.fTeam = team;
	gNetControl.mQueueMsg(&readyMsg, tNetMsg::kTeamReady, gNetControl.fn_004324ab(), -1, -1.0);
	fn_0046a62d("tactical");
	fn_0046a741();
}
