// Unit:      unsorted/fn_0052B000.cpp
// Functions: 0x0052b011 to 0x0052b327, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/fn_0042511e_tree.h"
#include "unsorted/fn_00534950_object.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0052db22_owner.h"
#include "unsorted/fn_0052db55_owner.h"
#include "unsorted/fn_0052db7e_owner.h"
#include "unsorted/fn_0058b434_owner.h"
#define fn_0052B000_cpp 1	// see tObject_0092deb4.h
#define tObject_0096ed60_fn_0052b327 1	// see tObject_0096ed60.h
struct tNetMsg_Header;
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/fn_0052afe4_Object.h"

// HYPOTHESIS: reads as the assignment of the member 0x0052afe4 copies.
// FUNCTION: STARFLEETOP 0x0052b011
fn_0052b011_Object& fn_0052b011_Object::fn_0052b011(const fn_0052b011_Object& other)
{
	m_00 = other.m_00;
	m_04 = other.m_04;
	m_08 = other.m_08;
	m_0c = other.m_0c;
	return *this;
}

// MATCH-ONLY: the library vector whose destructor is claimed as fn_0052db22_owner's (0x0052db22).
class fn_0052b083_vector
{
public:
	explicit fn_0052b083_vector(const std::allocator<int>& al = std::allocator<int>())
		: m_allocator(al), m_first(0), m_last(0), m_end(0) {}
	~fn_0052b083_vector() { ((fn_0052db22_owner*)this)->fn_0052db22(); }

	std::allocator<int>	m_allocator;
	fn_0052db22_elem*	m_first;
	fn_0052db22_elem*	m_last;
	fn_0052db22_elem*	m_end;
};

// MATCH-ONLY: the library map whose set-up is claimed as fn_0042511e_tree's (0x0042511e) and whose
// destructor is claimed as fn_0052db7e_owner's (0x0052db7e).
class fn_0052b083_map
{
public:
	explicit fn_0052b083_map(const std::less<int>& pred = std::less<int>(), const std::allocator<int>& al = std::allocator<int>())
		: m_allocator(al), m_compare(pred), m_multi(false) { ((fn_0042511e_tree*)this)->fn_0042511e(); }
	~fn_0052b083_map() { ((fn_0052db7e_owner*)this)->fn_0052db7e(); }

	std::allocator<int>	m_allocator;
	std::less<int>	m_compare;
	char	m_pad[2];
	void*	m_head;
	void*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

// HYPOTHESIS: a global at 0x0096ed60 of an unnamed class; its constructor 0x0052b083 and destructor 0x0052b1f2 are out of line.
// The members' types are those the constructor shows; what the two vectors hold is not known.
class fn_0052b083_Object
{
public:
	fn_0052b083_Object();
	~fn_0052b083_Object();

	fn_0052b083_vector	m_00;
	fn_0052b083_map	m_10;	// the place of each value of the table at 0x0085a788
	std::string	m_24;
	fn_005717f7_vector	m_34;	// destroyed through 0x00571a7a
	bool	m_44;
	int	m_48;
	int	m_4c;
	fn_00534950_object*	m_50;
	fn_0052b2d1_Member*	m_54;
	tString	m_58;
	tString	m_80;
	bool	m_a8;
	char	m_ac[0x188 - 0xac];
	int	m_188;
	int	m_18c;
	int	m_190;
	tString	m_194[10];
	int	m_324;
	int	m_328;
	bool	m_32c;
};
// FUNCTION: STARFLEETOP 0x0052b079
// FUNCTION: STARFLEETOP 0x0052b06d
// FUNCTION: STARFLEETOP 0x0052b063
fn_0052b083_Object g_0096ed60;

extern int g_0085a788[75];

// FUNCTION: STARFLEETOP 0x0052b083
fn_0052b083_Object::fn_0052b083_Object()
	: m_a8( false ), m_188( 0 ), m_18c( 0 ), m_190( 2 ), m_324( 0 ), m_328( 0 ), m_32c( false )
{
	m_50 = new fn_00534950_object;
	m_48 = 0;
	m_54 = new fn_0052b2d1_Member;
	m_44 = false;
	for( int i = 0; i < 75; i++ )
		*((fn_0052db55_owner*)&m_10)->fn_0052db55( &g_0085a788[i] ) = i;
	m_24 = "";
}

// HYPOTHESIS: one object owned outside the class; 0x0052da17 returns the pointer.
extern fn_0058b434_owner* g_0096f0d4;

// FUNCTION: STARFLEETOP 0x0052b1f2
fn_0052b083_Object::~fn_0052b083_Object()
{
	((tObject_0096ed60*)this)->fn_0052bf32();
	delete m_50;
	delete m_54;
	if( g_0096f0d4 )
	{
		delete g_0096f0d4;
		g_0096f0d4 = 0;
	}
}

// HYPOTHESIS: the destructor of the record that tSetupScript holds two of.
// FUNCTION: STARFLEETOP 0x0052b2d1
fn_0052b2d1_Member::~fn_0052b2d1_Member()
{
}

#include "unsorted/fn_0052b31f_owner.h"









// FUNCTION: STARFLEETOP 0x0052b31f
void fn_0052b31f_owner::fn_0052b31f()
{
	m_324 = 0;
}

#include "Source/network/tNetMsg_Header.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_00530b70_owner.h"
#include "unsorted/fn_0052bd86_owner.h"
#include "unsorted/fn_0052be16_owner.h"
#include "unsorted/fn_00534212_Object.h"
#include "unsorted/fn_0053554c_Object.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/fn_009199c8_object.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kBriefingText.h"
#include "unsorted/tNetMsg_kDisplayInGameMessage.h"
#include "unsorted/tNetMsg_kPlayerStatusChange.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT.h"
#include "unsorted/tNetMsg_kScriptPrimitive.h"
#include "unsorted/tNetMsg_kSetFinalDestination.h"
#include "unsorted/tNetMsg_kSetGoalIndicator.h"
#include "unsorted/tNetMsg_kSetPlayerShipID.h"
#include "unsorted/tNetMsg_kSetShipPlayerControlled.h"
#include "unsorted/tNetMsg_kSetTeamRelation.h"
#include "unsorted/tNetMsg_kShipScriptDescription.h"
#include "unsorted/tNetMsg_kTeamReady.h"
#include "unsorted/tNetMsg_kTeamScriptDescription.h"
#include "unsorted/tNetMsg_kTrackDistanceFromTarget.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/tShipSystemsInfo.h"

extern tEntityMgr g_008e1060;
extern int32 gValue_0090b670;
extern fn_00534212_Object *g_0096f0d8[128];
extern fn_009199c8_object *g_009199c8;
extern tScrollText_Base *g_0096908c;
extern tScrollText_Base *g_00969088;
// HYPOTHESIS: the colours of the scrolling texts.
extern const unsigned char g_007b0440[];
extern const unsigned char g_007b0444[];
extern const unsigned char g_007b0448[];

void fn_004cbd87(const char* spec, int index, tString& result);
int fn_00531003(int a1);
void fn_0060c3fa();
void fn_0060c41e();

// HYPOTHESIS: a team as the mission script takes it; the members follow the SDK's
// tTeamScriptDescription, whose fields the message carries.
class fn_0052b327_team : public fn_005cf073_owner
{
public:
	fn_0052b327_team() { fn_005cf073(); }

	int		fTeam;
	int		fRace;
	iTruth	fHumanControlled;
	int		fTeamTag;
	int		fTeamActorID;
};

// MATCH-ONLY: a ship as the mission script takes it. Its constructor and its destructor are claimed
// on two stand-in classes; this one calls both.
class fn_0052b327_ship
{
public:
	fn_0052b327_ship() { ((fn_0053554c_Object *)this)->fn_0053554c_Object::fn_0053554c_Object(); }
	~fn_0052b327_ship() { ((fn_0052be16_owner *)this)->fn_0052be16_owner::~fn_0052be16_owner(); }

	int		m_00[sizeof(fn_0052bd86_record) / 4];
};

// MATCH-ONLY: 0x005230dd is handed a float last; its claimed declaration says int, and the cast of
// the member keeps that symbol.
typedef bool (fn_0090bed4_Object::*fn_0052b327_relation)(int, int, int, float);

// MATCH-ONLY: 0x00530b70 is claimed as a member, but the original sets no object before its calls: it
// is likely a static member or a free function.
typedef int (*fn_0052b327_function)();
inline fn_0052b327_function AsFunction(int (fn_00530b70_owner::*member)())
{
	union
	{
		int (fn_00530b70_owner::*member)();
		fn_0052b327_function function;
	} call;
	call.member = member;
	return call.function;
}

// HYPOTHESIS: an inline setter of the ship: the signed radius of its test point.
inline void SetTrackedRadius(tEntityShip *ship, float radius)
{
	ship->field_924 = radius;
}

// HYPOTHESIS: the symbol table calls this tNetMsg_kTeamReady::~tNetMsg_kTeamReady, from the
// message's vtable, but it takes a message's header and its bytes and handles every message for the
// mission.
// FUNCTION: STARFLEETOP 0x0052b327
bool tObject_0096ed60::fn_0052b327(tNetMsg_Header *aHeader, const unsigned char *aBuffer)
{
	switch ((signed char)aHeader->field_10)
	{
	case 0x41:
		{
			tNetMsg_kTeamScriptDescription msg;
			msg.mStreamFrom(aBuffer);
			fn_0052b327_team team;
			team.fTeam = msg.fTeam;
			team.fRace = msg.fRace;
			team.fHumanControlled = msg.fHumanControlled;
			team.fTeamActorID = msg.fTeamActorID;
			team.fTeamTag = msg.fTeamTag;
			fn_0052c8e4((int)&team);
		}
		break;
	case 0x42:
		{
			tNetMsg_kShipScriptDescription msg;
			msg.mStreamFrom(aBuffer);
			fn_0052b327_ship ship;
			((fn_0052bd86_owner *)&msg)->fn_0052bd86((fn_0052bd86_record *)&ship);
			fn_0052c900((fn_0052c900_ship *)&ship);
		}
		break;
	case 0x43:
		{
			tNetMsg_kTeamReady msg;
			msg.mStreamFrom(aBuffer);
			fn_0052c5e6(msg.fTeam);
		}
		break;
	case 0x44:
		fn_0052c2bc();
		break;
	case 0x52:
		{
			tNetMsg_kSetShipPlayerControlled msg;
			msg.mStreamFrom(aBuffer);
			tEntity *ship = (tEntity *)g_008e1060.fn_0042496f(msg.fField4);
			if (ship)
			{
				ship->vfunction17();
				g_008e1060.mMarkIDasControledByPlayer(msg.fField4);
				if (gValue_0090b670 == 1)
				{
					tNetMsg_kSetPlayerShipID reply;
					reply.field_0x4 = msg.fField4;
					gNetControl.mQueueMsg(&reply, 0x3d, gNetControl.fn_00431c79(), -1, -1.0);
				}
				tID id = ship->fID;
				if (gObject_0092deb4->vfunction14(id) == -1)
				{
					tShipSystemMask mask;
					mask.fn_00447aa7((tObject_0042496f *)ship);
					gObject_0092deb4->vfunction93(&mask);
					mask.fn_00447b7a((tObject_0042496f *)ship);
				}
			}
		}
		break;
	case 0x3b:
		{
			tShipSystemsInfo msg;
			msg.mStreamFrom(aBuffer);
			fn_0052c8c8(&msg);
		}
		break;
	case 0x45:
		{
			tNetMsg_kDisplayInGameMessage msg;
			msg.mStreamFrom(aBuffer);
			if (msg.fField2C == 4)
			{
				g_0096908c->vfunction8(msg.fField4.mWideStr(), (long)g_007b0444);
			}
			else
			{
				g_00969088->vfunction8(msg.fField4.mWideStr(), (long)g_007b0448);
				tEntityShip *player = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
				if (player)
				{
					tCommunicationsOfficerSystem *officer = player->field_ad4->vfunction80();
					if (officer)
					{
						msg.fField4 += "\n";
						officer->fn_0043ae3e(fn_00531003(msg.fField2C), msg.fField4);
					}
				}
			}
		}
		break;
	case 0x46:
		{
			tShipSystemsInfo msg;
			msg.mStreamFrom(aBuffer);
			fn_0052c48f((fn_0052c48f_message *)&msg);
		}
		break;
	case 0x47:
		((fn_0052b083_Object *)this)->m_324 = 0;
		break;
	case 0x48:
		{
			tNetMsg_kBriefingText msg;
			msg.mStreamFrom(aBuffer);
			if (((fn_0052b083_Object *)this)->m_324 < 10)
				((fn_0052b083_Object *)this)->m_194[((fn_0052b083_Object *)this)->m_324++] = msg.fField4;
		}
		break;
	case 0x49:
		{
			tNetMsg_kPlayerStatusChange msg;
			msg.mStreamFrom(aBuffer);
			if (msg.fField4 != 0)
			{
				((fn_0052b083_Object *)this)->m_188 = msg.fFieldC;
				((fn_0052b083_Object *)this)->m_18c = msg.fField10;
				((fn_0052b083_Object *)this)->m_190 = msg.fField8;
				((fn_0052b083_Object *)this)->m_328 = msg.fField4;
				if (((fn_0052b083_Object *)this)->m_328 != 0x80000)
				{
					tString text;
					const unsigned char *colour;
					if (((fn_0052b083_Object *)this)->m_328 & 0x70000)
					{
						fn_004cbd87("MissionFail", 0, text);
						colour = g_007b0440;
					}
					else if (((fn_0052b083_Object *)this)->m_328 & 0xf)
					{
						fn_004cbd87("MissionComplete", 0, text);
						colour = g_007b0444;
					}
					else
					{
						fn_004cbd87("MsnIncomp", 0, text);
						colour = g_007b0440;
					}
					g_0096908c->vfunction8(text.mWideStr(), (long)colour);
				}
			}
		}
		break;
	case 0x4a:
		{
			tNetMsg_kSetTeamRelation msg;
			msg.mStreamFrom(aBuffer);
			gObject_0090be60->fn_00426f1a(msg.fField4);
			gObject_0090be60->fn_00426f1a(msg.fField8);
			gObject_0090be60->fn_004275fe(msg.fField4, msg.fField8, msg.fFieldC);
			(g_p0090bed4->*(fn_0052b327_relation)&fn_0090bed4_Object::fn_005230dd)(msg.fField4, msg.fField8, msg.fField10, msg.fField14);
		}
		break;
	case 0x4b:
		{
			tNetMsg_kScriptPrimitive msg;
			msg.mStreamFrom(aBuffer);
			switch (msg.fField8)
			{
			case 1:
				if (msg.fField4 >= 0 && msg.fField4 < AsFunction(&fn_00530b70_owner::fn_00530b70)())
				{
					if (g_0096f0d8[msg.fField4])
					{
						delete g_0096f0d8[msg.fField4];
						g_0096f0d8[msg.fField4] = 0;
					}
				}
				break;
			case 2:
				if (msg.fField4 >= 0 && msg.fField4 < AsFunction(&fn_00530b70_owner::fn_00530b70)())
				{
					if (g_0096f0d8[msg.fField4])
						g_0096f0d8[msg.fField4]->m_c08 |= 0x4000;
				}
				break;
			case 3:
				if (msg.fField4 >= 0 && msg.fField4 < AsFunction(&fn_00530b70_owner::fn_00530b70)())
				{
					if (g_0096f0d8[msg.fField4])
						g_0096f0d8[msg.fField4]->m_c08 |= 0x8000;
				}
				break;
			}
		}
		break;
	case 0x4c:
		{
			tNetMsg_kTrackDistanceFromTarget msg;
			msg.mStreamFrom(aBuffer);
			if (!gNetControl.fn_004317c3())
			{
				tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(msg.fFieldC);
				if (ship)
				{
					for (c_0043127f_node *player = gNetControl.fn_00431551(); player; player = player->next)
					{
						int id = player->field_68;
						if (id == g_008e1060.fn_0042370f(ship->fID))
						{
							ship->field_918 = msg.fField10;
							SetTrackedRadius(ship, msg.fField8);
							((vfunction33_result *)ship)->fn_004102a0(msg.fField4);
						}
					}
				}
			}
		}
		break;
	case 0x4d:
		{
			tNetMsg_kSetFinalDestination msg;
			msg.mStreamFrom(aBuffer);
			if (!gNetControl.fn_004317c3())
			{
				tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(msg.fField8);
				if (ship)
				{
					for (c_0043127f_node *player = gNetControl.fn_00431551(); player; player = player->next)
					{
						int id = player->field_68;
						if (id == g_008e1060.fn_0042370f(ship->fID))
						{
							ship->field_90c = msg.fFieldC;
							((vfunction33_result *)ship)->fn_004102a0(msg.fField4);
						}
					}
				}
			}
		}
		break;
	case 0x4e:
		{
			tNetMsg_kSetGoalIndicator msg;
			msg.mStreamFrom(aBuffer);
			g_009199c8->vfunction6(msg.fField4, (tEntity *)g_008e1060.fn_0042496f(msg.fField14));
			if (msg.fField4)
			{
				if (msg.fField8 != -1)
				{
					g_009199c8->vfunction8(msg.fField8, (tEntity *)g_008e1060.fn_0042496f(msg.fField14));
				}
				else
				{
					tMapPoint square;
					square.x = msg.fFieldC;
					square.y = msg.fField10;
					tPoint3 point;
					point = g_0090b734->fn_0060f2d9(square);
					g_009199c8->vfunction7(&point, (tEntity *)g_008e1060.fn_0042496f(msg.fField14));
				}
			}
		}
		break;
	case 0x4f:
		((tObject_0096ed60 *)&g_0096ed60)->fn_0052c692();
		gNetControl.mQueueMsg(0, 0x6a, -1, -1.0);
		((fn_0052db22_owner *)&g_0096ed60.m_00)->fn_0052dbd3(g_0096ed60.m_00.m_first, g_0096ed60.m_00.m_last);
		fn_0060c3fa();
		fn_0060c41e();
		break;
	case 0x50:
		fn_0052c995();
		break;
	case 0x5c:
		{
			tNetMsg_kQUERRYREQUEST_HEALTH msg;
			msg.mStreamFrom(aBuffer);
			int team = gObject_0090be60->fn_0042748f(msg.field_0xc);
			fn_0052c6cf(team, msg.field_0xc, 0x1000000, 0, msg.field_0x4, msg.field_0x8, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		break;
	case 0x5d:
		{
			tNetMsg_kQUERRYREQUEST_HEALTH msg;
			msg.mStreamFrom(aBuffer);
			int team = gObject_0090be60->fn_0042748f(msg.field_0xc);
			fn_0052c6cf(team, msg.field_0xc, 0x1000000, 2, msg.field_0x4, msg.field_0x8, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		break;
	case 0x5e:
		{
			tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE msg;
			msg.mStreamFrom(aBuffer);
			int team = gObject_0090be60->fn_0042748f(msg.field_0xc);
			fn_0052c6cf(team, msg.field_0xc, 0x1000000, 1, msg.field_0x4, 0, 0, 0, *(float *)&msg.field_0x8, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		break;
	case 0x68:
		{
			tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT msg;
			msg.mStreamFrom(aBuffer);
			int team = gObject_0090be60->fn_0042748f(msg.field_0x10);
			fn_0052c6cf(team, msg.field_0x10, 0x800000, 0, msg.field_0x4, msg.field_0x8, msg.field_0xc, msg.field_0x14, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		break;
	case 0x69:
		{
			tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT msg;
			msg.mStreamFrom(aBuffer);
			int team = gObject_0090be60->fn_0042748f(msg.field_0x10);
			fn_0052c6cf(team, msg.field_0x10, 0x800000, 2, msg.field_0x4, msg.field_0x8, msg.field_0xc, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		break;
	default:
		return false;
	}
	return true;
}
