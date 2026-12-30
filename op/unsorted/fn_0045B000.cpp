// MATCH-ONLY: slot 69 of the object at 0x0092deb4 with the argument 0x0045b26e passes.
#define TOBJECT_0092DEB4_VFUNCTION69_TEXT
#include <string.h>
#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "Tiger/tstring.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_00419be0_owner.h"
#include "unsorted/fn_00426988_Class.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/fn_00462b0d_elem.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/fn_0060ceba_Object.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"
#include "unsorted/tNetMsg_kReadyToStart.h"
#include "unsorted/tNetMsg_kSelectMap.h"
#include "unsorted/tNetMsg_kSetPlayerReady.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"

class tMatchedMission;
C_0060e11e *fn_0060e11e();
int fn_0060e124();
tMatchedMission *fn_005edc3b();

// FUNCTION: STARFLEETOP 0x0045b267
const tNetMsg::tMapItem *kNetMsg_CreatePhysicalEntity::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0x4),
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0x8),
		MAKE_NMMI(kNetMsg_CreatePhysicalEntity, field_0xc),
		{	0, 0	}	// Terminator
	};
	return(map);
}

extern tEntityMgr g_008e1060;
extern const char g_0083b39c[];
extern const char g_0083b3ac[];

short ArcTangent(float x, float y);
tObject_0042496f *fn_00409793(tShipSpecs *specs, int param_2, int param_3, int param_4, int param_5);
void *fn_0047f79f();
void __stdcall fn_004828ad( tObject_0042496f *entity );
void __fastcall fn_00522e6d(fn_0090bed4_Object *self, int, char param_1, int param_2);
void __fastcall fn_00522e86(char *self);
long __fastcall fn_005e8efa( void* self );
void __stdcall fn_0045b6ec(int aID, tString *aName, char *aShipName, int aShipID, int a, int b);

// MATCH-ONLY: three callees of 0x0045b26e are claimed as free functions, since they never read ecx
// or take a dummy edx argument; the original calls each as a member, with the object in ecx and
// the rest on the stack.
typedef void (fn_005ee1f6_owner::*tRestoreShip)(tObject_0042496f *entity);
static inline tRestoreShip RestoreShip(void (__stdcall *function)(tObject_0042496f *))
{
	union
	{
		void (__stdcall *function)(tObject_0042496f *);
		tRestoreShip member;
	} call;
	call.function = function;
	return call.member;
}

typedef void (fn_0090bed4_Object::*tMapShip)(int key, int id);
static inline tMapShip MapShip(void (__fastcall *function)(fn_0090bed4_Object *, int, char, int))
{
	union
	{
		void (__fastcall *function)(fn_0090bed4_Object *, int, char, int);
		tMapShip member;
	} call;
	call.function = function;
	return call.member;
}

typedef void (fn_004587a5_Object::*tListShip)(int aID, tString *aName, char *aShipName, int aShipID, int a, int b);
static inline tListShip ListShip(void (__stdcall *function)(int, tString *, char *, int, int, int))
{
	union
	{
		void (__stdcall *function)(int, tString *, char *, int, int, int);
		tListShip member;
	} call;
	call.function = function;
	return call.member;
}

// MATCH-ONLY: the same for 0x005e8efa, a getter that several classes share; only as a member call
// does VC6 keep the entity manager's address in ebx from here on.
typedef long (tEntityMgr::*tGetPlayer)();
static inline tGetPlayer GetPlayer(long (__fastcall *function)(void *))
{
	union
	{
		long (__fastcall *function)(void *);
		tGetPlayer member;
	} call;
	call.function = function;
	return call.member;
}

// Creates the ship a kCreateShipFromSpec message describes. A message without an ID is given one
// and sent on instead.
// FUNCTION: STARFLEETOP 0x0045b26e
void fn_004587a5_Object::fn_0045b26e( tNetMsg_kCreateShipFromSpec *aMessage )
{
	if (aMessage->field_0x20 == -1)
	{
		if (!aMessage->field_0x41 || gObject_0092deb4->vfunction33() == aMessage->field_0x44)
		{
			aMessage->field_0x20 = g_008e1060.mGetNextPlayerID();
			gNetControl.mQueueMsg(aMessage, 0xd, -1, -1.0);
		}
		return;
	}

	static tObject_0040ce21 marker("We can Rebuild it, but why?");
	tShipSpecs specs;
	specs.fn_00408ff5(&aMessage->field_0x24, 1);
	tEntityShip *ship = (tEntityShip *)fn_00409793(&specs, aMessage->field_0x20, 1, (int)aMessage->field_0x74, aMessage->field_0x27c);
	if ((g_008e1060.*GetPlayer(fn_005e8efa))() ==aMessage->field_0x20)
	{
		tNetMsg_kReadyToStart msg;
		msg.field_0x4 = gNetControl.fn_00431c79();
		gNetControl.mQueueMsg(&msg, 0x31, -1, 0.0);
	}
	if (ship)
	{
		ship->fID = aMessage->field_0x20;
		ship->fBelongsToHumanFleet = aMessage->field_0x41;
		ship->field_a14 = (aMessage->field_0x278 & 0x1000) != 0;
		if ((ship->fClassification & 2) && !(ship->fClassification & 0x208))
		{
			ship->vfunction43(aMessage->field_0x74);
			ship->vfunction45(aMessage->field_0x4c.mCharStr(0));
		}
		((tObject_0042496f_member *)ship->field_ad4)->vfunction39();
		int race = specs.m_0c;
		if (ship->field_870 == 0x18 || ship->field_870 == 0x1b)
		{
			ship->fProperties |= 0xb;
			ship->vfunction10(kTrue);
			if (strcmp(ship->field_87d, g_0083b3ac) == 0)
				ship->vfunction15(150.035f);
			else if (strcmp(ship->field_87d, g_0083b39c) == 0)
				ship->vfunction15(200.0f);
		}
		ship->fCurrPos.mSet(aMessage->field_0x4.x, aMessage->field_0x4.y, aMessage->field_0x4.z);
		ship->fLastPos = ship->fCurrPos;
		ship->field_0x90 = aMessage->field_0x1c;
		ship->fn_00415628(aMessage->field_0x1c, 0);
		ship->field_8a4 = 0.0f;
		ship->field_8a0 = 0.0f;
		g_008e1060.mAddEntity(ship);
		((vfunction33_result *)ship)->fn_00410243(aMessage->field_0x44, 0);
		if (gObject_0090b730.fn_0060ca4f() != 1)
		{
			fn_005ee1f6_owner *mission = reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b());
			if (mission)
			{
				tEntity *entity = g_008e1060.fn_004249c0(ship);
				if (entity)
					mission->fn_005ee3f7((tObject_0042496f *)entity);
			}
		}
		else
		{
			fn_005ee1f6_owner *skirmish = (fn_005ee1f6_owner *)fn_0047f79f();
			if (skirmish)
			{
				tEntity *entity = g_008e1060.fn_004249c0(ship);
				if (entity)
					(skirmish->*RestoreShip(fn_004828ad))((tObject_0042496f *)entity);
			}
		}
		if (aMessage->field_0x44 != -1)
		{
			fn_00426988_Class *team = (fn_00426988_Class *)gObject_0090be60->fn_00426f1a(aMessage->field_0x44);
			if (team->me0 == -2)
			{
				team->me0 = race;
				team->me4 = race;
			}
		}
		ship->vfunction51();
		ship->vfunction50();
		if (aMessage->field_0x40 && g_008e1060.fn_004235fa(ship->fID))
			ship->vfunction16();
		else
			ship->vfunction17();
		if (aMessage->field_0x41 && g_008e1060.fn_004235fa(ship->fID))
		{
			tString name(aMessage->field_0x74);
			int shipClass = ship->field_870;
			int id = ship->fID;
			(this->*ListShip(fn_0045b6ec))(id, &name, ship->field_87d, shipClass, (int)aMessage->field_0x74, ((fn_00419be0_owner *)ship)->fn_00419be0());
		}
		tPoint3 direction = aMessage->field_0x10 - aMessage->field_0x4;
		if (direction.mNormalize())
		{
			ship->field_0x90 = ArcTangent(direction.x, direction.y) & 0x1fff;
			ship->fn_00415628(ship->field_0x90, 0);
		}
		if (aMessage->field_0x48)
		{
			int id = ship->fID;
			if (g_0090b670.m00 == 2)
			{
				ship->vfunction17();
				g_008e1060.mMarkIDasControledByPlayer(gObject_0092deb4->vfunction13(0));
			}
			if (g_0090b670.m00 != 2)
			{
				bool complete = gObject_0096ed60.fn_0052c6ac(aMessage->field_0x44, aMessage->field_0x48, id, aMessage->field_0x274);
				(g_p0090bed4->*MapShip(fn_00522e6d))(aMessage->field_0x48, id);
				if (complete)
					fn_00522e86((char *)g_p0090bed4);
			}
			if (fn_0060e124() == 0 || fn_0060e124() == 1)
			{
				if (race != gObject_0092deb4->vfunction39())
					gObject_0092deb4->vfunction69(specs.m_14);
			}
		}
	}
}

// HYPOTHESIS: it never reads ecx, so it is written as a free function; 0x0045b26e passes its this.
// FUNCTION: STARFLEETOP 0x0045b6ec
void __stdcall fn_0045b6ec(int aID, tString *aName, char *aShipName, int aShipID, int a, int b)
{
	int index = gObject_0092deb4->vfunction11(aID);
	if (index < 0)
	{
		index = gObject_0092deb4->vfunction9();
		if ((unsigned int)index >= 6)
			return;
		gObject_0092deb4->vfunction3(aShipName, aShipID, index, a, b);
		if (a)
			*aName = *gObject_0092deb4->vfunction21(index);
		else
			*aName = (const char *)0;
	}
	gObject_0092deb4->vfunction10(aID, index, 0);
}

inline tNetMsg_kSetPlayerReady::tNetMsg_kSetPlayerReady( unsigned char ready )
{
	fField4 = gNetControl.fn_00431c79();
	fField8 = ready;
}

// FUNCTION: STARFLEETOP 0x0045b76b
void fn_004587a5_Object::fn_0045b76b( unsigned char a )
{
	tNetMsg_kSetPlayerReady msg( a );
	gNetControl.mQueueMsg( &msg, 0x29, -1, -1.0 );
}

// MATCH-ONLY: 0x0060cf28 is declared to take an int and return nothing; here it is given the
// script's name and its result is kept.
typedef int (fn_0060ceba_Object::*fn_0060cf28_call)( const char *aName );

// Loads the script with the name and keeps what the loader returns beside it.
// FUNCTION: STARFLEETOP 0x0045b7ad
void fn_004587a5_Object::fn_0045b7ad( const char *aName )
{
	gObject_0090b730.fn_0060ca20();
	gObject_0090b730.m_00 = reinterpret_cast<C_0060cf03 *>(new fn_0060ceba_Object);
	if (gObject_0090b730.m_00)
	{
		if (gNetControl.fn_004317c3())
			reinterpret_cast<fn_0060ceba_Object *>(gObject_0090b730.m_00)->fn_0060cef7();
		gObject_0090b730.m_04 = (reinterpret_cast<fn_0060ceba_Object *>(gObject_0090b730.m_00)->*reinterpret_cast<fn_0060cf28_call>(&fn_0060ceba_Object::fn_0060cf28))(aName);
	}
	m10[0] = 0;
}

// Passes two values of each player whose field_6C is set to the mission, then sends the players
// the map and the script to play.
// FUNCTION: STARFLEETOP 0x0045b82f
void fn_004587a5_Object::fn_0045b82f( const char *aName )
{
	C_0060e11e *script = fn_0060e11e();
	fn_004309ad_Object settings;
	gNetControl.fn_00433ca0(&settings, 0);
	for (c_0043127f_node *node = gNetControl.fn_00431551(); node; node = node->next)
	{
		if (node->field_6C)
		{
			int32 value7C = node->field_7C;
			int32 value70 = node->field_70;
			gObject_0096ed60.fn_0052c670(value70, value7C);
			if (!node->field_94)
				gNetControl.fn_00433fca(node->field_68);
		}
	}
	tNetMsg_kSelectMap msg;
	int index = settings.m_2;
	if (fn_0060e124() == 0 || fn_0060e124() == 1)
		index = reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b())->fn_005ee289();
	// MATCH-ONLY: the exe shares the getter 0x0055e877 between classes; here it returns a
	// std::string of the script's element.
	{
		tString text((const std::string &)((const nStoredProcedureArguments::tGetCharactersRequest *)&(*(std::vector<fn_00462b0d_elem> *)script->m_8c)[index])->fn_0055e877());
		msg.field_10 = text;
	}
	msg.field_38 = aName;
	gNetControl.mQueueMsg(&msg, 0x3c, -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0045b962
unsigned char fn_0045b962( int a )
{
	a >>= 8;
	if (a <= 0)
		return 6;
	unsigned char bits = 1;
	while (a != 1)
	{
		a >>= 1;
		bits++;
	}
	return bits;
}
