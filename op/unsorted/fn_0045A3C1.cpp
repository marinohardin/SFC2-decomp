// Unit:      unsorted/fn_0045A3C1.cpp
// Functions: 0x0045a3c1 to 0x0045ad95, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the message's inline destructor, which 0x0045a9c4 has expanded.
#define CREATE_SHIP_INLINE_DTOR
#include <string.h>

#include "Tiger/tgthread.h"
#include "Tiger/tgStrMgr.h"

#include "Tiger/tstring.h"

#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00424d28_class.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0045a7c2_Object.h"
#include "unsorted/fn_0045d459_Object.h"
#include "Source/shipsys/tractor.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_0042d5ff_owner.h"
#include "unsorted/tApplication.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/c_008cc580.h"
#include "unsorted/fn_005298A6.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0060ceba_Object.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "unsorted/tEntityAsteroid.h"
#include "unsorted/tEntity_Astral_Edge_O_Space.h"
#include "unsorted/tEntity_Astral_Fissure.h"
#include "unsorted/tEntity_Astral_Hypermass.h"
#include "unsorted/tEntity_Astral_Organian.h"
#include "unsorted/tEntity_Astral_Pulsar.h"
#include "unsorted/tEntity_Astral_Sun.h"
#include "unsorted/tEntity_Astral_WormHole.h"
#include "unsorted/tEntity_Corpses.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"
#include "unsorted/tNetMsg_kSelectMap.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0090b730.h"

// MATCH-ONLY: slot 4 of the object at 0x00967af4, which 0x0045a580 calls with 0 or 0x005ee2ab's
// result; declared here and not in the shared class, where it changes the code of tDroneRack.cpp.
class fn_0045a580_type : public fn_00967af4_type
{
public:
	virtual void vfunction5( long a );
};

extern tEntityMgr g_008e1060;
extern char g_00917e74;

// HYPOTHESIS: the class is not known; its destructor destroys the two strings.
class fn_0045a3c1_owner
{
public:
	~fn_0045a3c1_owner();

	char	pad00[0x10];
	tString	field_10;
	tString	field_38;
};

// FUNCTION: STARFLEETOP 0x0045a3c1
fn_0045a3c1_owner::~fn_0045a3c1_owner()
{
	// The body is empty in the original: the compiler destroys the two members.
}

class fn_0040c28c_object;
fn_0040c28c_object *fn_0040c28c();

extern tScrollText_Base* g_0096908c;
extern float g_0079e0cc;
extern fn_0042d5ff_owner g_008f5340;
extern fn_0045d459_Object g_0090bed8;

// Clears and places the scrolling text, and tells the other players when this player's model
// size file has changed since the launch.
// HYPOTHESIS: the object 0x0040c28c returns is the application, whose display width is read here.
// FUNCTION: STARFLEETOP 0x0045a3f7
void fn_004587a5_Object::fn_0045a3f7()
{
	if (m12)
	{
		m01 = 1;
		g_0096908c->vfunction2();
		g_0096908c->vfunction10(0xd2, 0x32, ((tApplication *)fn_0040c28c())->fn_0069a940() - 10, 300);
		g_0096908c->vfunction11(g_0079e0cc);
		c_0043127f_node *player = gNetControl.fn_004314f5(gNetControl.fn_00431c79());
		if (player && player->field_94 && g_008f5340.fn_0042d67b() == true)
		{
			tString name(player->field_4);
			tString text(name + "'s model size file has been modified since launch (possible cheat attempt).");
			gNetControl.fn_004338f8(text, false, 1);
		}
		g_0090bed8.fn_0045d500();
	}
}

// HYPOTHESIS: calls slot 2 of every entity in the list.
// FUNCTION: STARFLEETOP 0x0045a4f9
void fn_004587a5_Object::fn_0045a4f9()
{
	tEntity *entity = g_008e1060.fn_0055f269();
	while (entity)
	{
		tEntity *next = entity->fPrev;
		entity->vfunction3();
		entity = next;
	}
}

// MATCH-ONLY: an access declaration, so that the function below reaches tEntityMgr's protected
// host flag.
struct fn_0045a51a_access : public tEntityMgr
{
	tEntityMgr::fHost;
};

// FUNCTION: STARFLEETOP 0x0045a51a
void fn_004587a5_Object::fn_0045a51a()
{
	g_00917e74 = 0;
	fn_0045a580();
	int state = gNetControl.fn_004317bd();
	if (state == 0)
	{
		gNetControl.fn_00431917();
		state = gNetControl.fn_004317bd();
	}
	if (state == 1)
	{
		gNetControl.fn_004325a9(8);
		state = gNetControl.fn_004317bd();
	}
	if (state & 2)
	{
		gNetControl.fn_004319c0();
		g_008e1060.mSetPlayerNumber(gNetControl.fn_00431c79());
		static_cast<fn_0045a51a_access &>(g_008e1060).fHost = kTrue;
	}
}

extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern tScrollText_Base *g_00969088;
extern c_008cc580 *g_008cc580;

class tMatchedMission;
tMatchedMission *fn_005edc3b();
int fn_0046abb9();
int fn_0046abc5();
void __fastcall fn_00522679(char *self);
void fn_00509970();

// Places the two scrolling texts and resets the game speed; the first call also makes the tractor
// clumps and sets the sound volumes.
// HYPOTHESIS: 0x0046abb9 and 0x0046abc5 return the display's width and height.
// FUNCTION: STARFLEETOP 0x0045a580
void fn_004587a5_Object::fn_0045a580()
{
	int width = fn_0046abb9();
	int height = fn_0046abc5();
	g_0096908c->vfunction2();
	g_0096908c->vfunction10(0xf0, 0x46, width - 10, 300);
	g_0096908c->vfunction11(g_0079e0cc);
	g_00969088->vfunction2();
	g_00969088->vfunction10(width - 230, height - 230, width - 10, height - 30);
	g_00969088->vfunction11(g_0079e0cc);
	((fn_0045d3ad_Object *)&g_0090bed8)->fn_0045d3fd(1.0f);
	if (!g_0090be5c)
	{
		// HYPOTHESIS: the clumps' constructor (0x005298a6) is claimed on a class of its own.
		g_0090be5c = (tObject_00455897 *)new fn_005298a6_Object;
		fn_00522679((char *)g_p0090bed4);
		int globalVolume = g_008cc580->fn_vtbl_10("Sound", "GlobalVolume", 100);
		int musicVolume = g_008cc580->fn_vtbl_10("Sound", "MusicVolume", 50);
		int voiceVolume = g_008cc580->fn_vtbl_10("Sound", "VoiceVolume", 50);
		g_0084b47c->vfunction17(globalVolume);
		g_0084b47c->vfunction24(musicVolume);
		g_0084b47c->vfunction19(voiceVolume);
	}
	fn_00509970();
	int state = gObject_0090b730.fn_0060ca4f();
	if (state != 4 && state != 5)
		((fn_0045a580_type *)g_00967af4)->vfunction5(0);
	else
		((fn_0045a580_type *)g_00967af4)->vfunction5(reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b())->fn_005ee2ab());
}

extern fn_00426e9b_Class *g_0090be60;
extern int g_008e0824;
extern int g_00c7c140;

fn_0045a7c2_Object* fn_0045a7c2();

// FUNCTION: STARFLEETOP 0x0045a720
void fn_004587a5_Object::fn_0045a720()
{
	if (g_0090be60)
	{
		gObject_0092deb4->fn_004d16ec();
		if (g_0090be60)
			g_0090be60->fn_00426ee2();
	}
	if (g_0090be5c)
	{
		tObject_00455897 *clumps = g_0090be5c;
		if (clumps)
		{
			clumps->dc_DeleteClumps();
			operator delete(clumps);
		}
		g_0090be5c = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0045a76a
void fn_004587a5_Object::fn_0045a76a()
{
	g_0090bed8.fn_0045d459();
	g_008e0824 = g_00c7c140;
	fn_0045a7c2()->v44();
	fn_00458b0c();
	fn_0045a7c2()->v44();
	if (m01)
		fn_004589a0();
	else
		fn_0045a3f7();
	fn_0045a7c2()->v44();
}

// Sends the players the map and the script to play.
// FUNCTION: STARFLEETOP 0x0045a837
void fn_004587a5_Object::fn_0045a837( const char *aMap, const char *aScript, int a )
{
	tNetMsg_kSelectMap msg;
	static tObject_0040ce21 marker("Right Here, X marks the spot");
	msg.field_10 = aMap;
	msg.field_38 = aScript;
	msg.field_4 = a - 1;
	gNetControl.mQueueMsg(&msg, 40, a, -1, -1.0);	// 40: kSelectMap
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a8e1 _$E33

// MATCH-ONLY: 0x0060cf1a is declared to return nothing; here its result, the map, is kept.
typedef tMissionMap *(fn_0060ceba_Object::*fn_0060cf1a_map)( int a );

// Loads the mission's map and passes one of its points on.
// FUNCTION: STARFLEETOP 0x0045a8e2
void fn_004587a5_Object::fn_0045a8e2( int a1, int a2, short aIndex )
{
	static tObject_0040ce21 marker("UPS!!!!");
	gObject_0090b730.fn_0060ca20();
	gObject_0090b730.m_00 = reinterpret_cast<C_0060cf03 *>(new fn_0060ceba_Object(a1));
	if (aIndex == 0 && gObject_0090b730.m_00)
		reinterpret_cast<fn_0060ceba_Object *>(gObject_0090b730.m_00)->fn_0060cef7();
	gObject_0090b730.m_04 = (int)(reinterpret_cast<fn_0060ceba_Object *>(gObject_0090b730.m_00)->*reinterpret_cast<fn_0060cf1a_map>(&fn_0060ceba_Object::fn_0060cf1a))(a2);
	bool found;
	tPoint3 point;
	point = ((tMissionMap *)gObject_0090b730.m_04)->dc_GetShipStart(aIndex, &found);
	gObject_0092deb4->vfunction64(point);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a9c3 _$E35

extern fn_0040a621_List g_008949a0;
extern tStrMgrCore g_008f5118;

// Sends the message that creates one of the player's ships at the player's place on the map; the
// ships after the first stand beside it.
// FUNCTION: STARFLEETOP 0x0045a9c4
void fn_004587a5_Object::fn_0045a9c4( const char *aClassName, int aID, int aTeam, int aIndex )
{
	static tObject_0040ce21 marker("We can Rebuild him");
	if (aClassName)
	{
		tShipSpecs specs;
		bool known = g_008949a0.dc_FindShipSpecs(aClassName, &specs);
		if (known)
		{
			tNetMsg_kCreateShipFromSpec msg;
			msg.field_0x4 = gObject_0092deb4->vfunction65();
			msg.field_0x1c = 0;
			msg.field_0x20 = aID;
			msg.field_0x44 = aTeam;
			tString name(*reinterpret_cast<fn_00424d28_class &>(g_008f5118).fn_00424d46(specs.m_14));
			name.mEndStrAt(0x1f);
			strncpy(msg.field_0x74, name.mCharStr(0), 0x20);
			msg.field_0x4c = gObject_0090b730.fn_0060c982(msg.field_0x74);
			switch (aIndex)
			{
				default:
					msg.field_0x4 = msg.field_0x4 + tPoint3(aIndex * -15.0f,aIndex * 25.0f, 0.0f);
					break;
				case 1:
					msg.field_0x4 = msg.field_0x4 + tPoint3(25.0f, 25.0f, 0.0f);
					msg.field_0x40 = 1;
					// The original has no break here: the second ship is moved twice.
				case 2:
					msg.field_0x4 = msg.field_0x4 + tPoint3(-25.0f, 25.0f, 0.0f);
					msg.field_0x40 = 1;
					break;
				case 0:
					msg.field_0x40 = 0;
					break;
			}
			specs.fn_00408ff5(&msg.field_0x24, 2);
			gNetControl.mQueueMsg(&msg, 0xd, -1, -1.0);
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045ac68 _$E37

bool fn_0046a62d( char *name );

// Handles a tNetMsg_kSelectMap: loads the map it names, creates the player's ships and starts the
// battle.
// FUNCTION: STARFLEETOP 0x0045ac69
void fn_004587a5_Object::fn_0045ac69( const unsigned char *aBuffer )
{
	tNetMsg_kSelectMap msg;
	msg.mStreamFrom(aBuffer);
	// HYPOTHESIS: 0x0045a8e2 is declared with two ints; what it gets are the message's strings.
	fn_0045a8e2((int)&msg.field_10, (int)&msg.field_38, msg.field_4);
	fn_0045acf2();
	fn_0045a580();
	gNetControl.fn_00433f3e();
	m00 = 0;
	fn_0046a62d("tactical");
}

// Creates every ship the player has, giving an ID to each that has none.
// FUNCTION: STARFLEETOP 0x0045acf2
void fn_004587a5_Object::fn_0045acf2()
{
	if (gObject_0092deb4)
	{
		g_008e1060.mMarkIDasControledByPlayer(gObject_0092deb4->vfunction13(0));
		int team = gObject_0092deb4->vfunction33();
		int count = gObject_0092deb4->vfunction9();
		for (int i = 0; i < count; i++)
		{
			int id = gObject_0092deb4->vfunction13(i);
			if (!id)
			{
				id = g_008e1060.mGetNextPlayerID();
				gObject_0092deb4->vfunction10(id, 0, 0);
			}
			fn_0045a9c4(gObject_0092deb4->vfunction19(i), id, team, i);
		}
	}
}

void fn_0041267e(tPoint3 *aPos, tID aID);
void fn_00412831(tPoint3 *aPos, tID aID);

// MATCH-ONLY: an access declaration, so that the function below reads tEntityMgr's protected
// index of the next free astral entity.
struct fn_0045ad95_access : public tEntityMgr
{
	tEntityMgr::fNextAstralIndexFree;
};

// Handles a kNetMsg_CreatePhysicalEntity: creates the entity of the message's kind, with its ID
// and at its place.
// FUNCTION: STARFLEETOP 0x0045ad95
void fn_004587a5_Object::fn_0045ad95( const unsigned char *aBuffer )
{
	static tObject_0040ce21 marker("We can Rebuild her");
	kNetMsg_CreatePhysicalEntity msg;
	msg.mStreamFrom(aBuffer);
	switch (msg.field_0x8)
	{
		case 2:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(2);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 1:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(1);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 0:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(0);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 5:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(5);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 4:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(4);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 3:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(3);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 6:
			{
				tEntity_Corpses *entity = new tEntity_Corpses;
				if (entity)
				{
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
		case 7:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Sun *entity = new tEntity_Astral_Sun;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68((int)"yellowsun");
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 8:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Hypermass *entity = new tEntity_Astral_Hypermass;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68("");
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 15:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Fissure *entity = new tEntity_Astral_Fissure;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68("");
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 16:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Organian *entity = new tEntity_Astral_Organian;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68("");
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 17:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Pulsar *entity = new tEntity_Astral_Pulsar;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68("");
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 14:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_WormHole *entity = new tEntity_Astral_WormHole;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68("");
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 9:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Edge_O_Space *entity = new tEntity_Astral_Edge_O_Space;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68(0);
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 10:
			{
				int index = static_cast<fn_0045ad95_access &>(g_008e1060).fNextAstralIndexFree;
				if (index >= 0)
				{
					tEntity_Astral_Edge_O_Space *entity = new tEntity_Astral_Edge_O_Space;
					if (entity)
					{
						entity->fID = msg.field_0x4;
						entity->fn_0041089e(&msg.field_0xc);
						entity->vfunction68(1);
						g_008e1060.mAddEntity(entity);
						g_008e1060.mAddAstralEntity(entity, index);
					}
				}
			}
			break;
		case 11:
		case 12:
		case 13:
			fn_0041267e(&msg.field_0xc, msg.field_0x4);
			break;
		case 19:
			fn_00412831(&msg.field_0xc, msg.field_0x4);
			break;
		default:
			{
				tEntityAsteroid *entity = new tEntityAsteroid;
				if (entity)
				{
					entity->fn_004107a4(0);
					entity->fID = msg.field_0x4;
					entity->fn_0041089e(&msg.field_0xc);
					g_008e1060.mAddEntity(entity);
				}
			}
			break;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045b26d _$E39

// MATCH-ONLY: exists only to make this unit emit tCoopThreadPart::Search_tCoopThreadPart
// (0x0045a7c2, claimed in Tiger/tgthread.h) out of line; not a function of the original.
tCoopThreadPart *fn_emit_0045a7c2()
{
	return BindPart( tCoopThreadPart );
}
