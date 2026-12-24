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
C_0060e11e *fn_0060e11e();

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
