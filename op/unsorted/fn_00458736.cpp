// MATCH-ONLY: the declarations only 0x00458b0c needs, and the inline members it has expanded.
#define TNETCONTROL_FN_004342EB
#define TOBJECT_0096ED60_FN_0052C69F
#define CREATE_SHIP_INLINE_DTOR
#define SET_PLAYER_READY_PLAIN_CONSTRUCTOR
#define FN_0045D3AD_OBJECT_DESTRUCTOR
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tcrandsequence.h"

// HYPOTHESIS: six pairs of a key and a value.
extern int g_00842c40[6][2];

// The class is in unsorted/fn_004587a5_Object.h; empty lines keep the line numbers.
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0092deb4.h"
#include "Source/entity/entity_physical.h"
#include "Source/shipsys/tractor.h"
#include "unsorted/fn_0051d5d9_Holder.h"
#include "unsorted/tEntityNameManager.h"
#include "unsorted/tShipSpecManager.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/tObject_0090b730.h"




// HYPOTHESIS: a global tMatrix at 0x0090bf30; its name is not known.
// FUNCTION: STARFLEETOP 0x00458709
// FUNCTION: STARFLEETOP 0x0045871a
tMatrix g_0090bf30;

// FUNCTION: STARFLEETOP 0x0045874c
// FUNCTION: STARFLEETOP 0x00458740
// FUNCTION: STARFLEETOP 0x00458736
fn_004587a5_Object g_0090bf18;

extern int g_00842c3c;	// the SynchWait setting in milliseconds; not above zero until it is read
extern unsigned long g_0090bf78;	// the network time at which the wait for the other players began, or 0

// FUNCTION: STARFLEETOP 0x00458776
// FUNCTION: STARFLEETOP 0x0045876a
// FUNCTION: STARFLEETOP 0x00458760
fn_0045d3ad_Object g_0090bed8;

// FUNCTION: STARFLEETOP 0x00458780
int* fn_00458780(int key)
{
	for (int i = 0; i < 6; i++) {
		if (g_00842c40[i][0] == key)
			return &g_00842c40[i][1];
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004587a5
fn_004587a5_Object::fn_004587a5_Object()
{
	m01 = 0;
	m04 = 1;
	m08 = 0;
	m0c = 0;
	m12 = 0;
}

// FUNCTION: STARFLEETOP 0x004587bd
fn_004587a5_Object::~fn_004587a5_Object()
{
	fn_00458928();
}

// MATCH-ONLY: the manifest reads a global's definition only without parentheses, so the bit size
// that selects the constructor is a typed constant instead of a cast argument.
const int8u kBitSize_0090bea0 = 31;
// FUNCTION: STARFLEETOP 0x004587e9
// FUNCTION: STARFLEETOP 0x004587dd
// FUNCTION: STARFLEETOP 0x004587cc
tCRandomSequence g_0090bea0 = kBitSize_0090bea0;
// FUNCTION: STARFLEETOP 0x00458818
// FUNCTION: STARFLEETOP 0x0045880c
// FUNCTION: STARFLEETOP 0x004587fd
tCRandomSequence g_0090be68;

// FUNCTION: STARFLEETOP 0x00458842
// FUNCTION: STARFLEETOP 0x00458836
// FUNCTION: STARFLEETOP 0x0045882c
tObject_0090b730 gObject_0090b730;


extern tEntityMgr g_008e1060;
extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern float g_0090bee0;	// the frame's time

void fn_0050c7c6();	// HYPOTHESIS: 0x004589a0 calls it with no arguments

extern fn_0051d5d9_Holder g_0096e7c8;
extern tEntityNameManager g_008f5118;
extern tShipSpecManager g_008949a0;
extern fn_00426e9b_Class *g_0090be60;
extern tNetControl g_008f5b98;

// Sets the game's objects up: the random numbers, the network, the ship list, the names, the
// teams and the object at 0x0090bed4.
// FUNCTION: STARFLEETOP 0x0045884c
bool fn_004587a5_Object::fn_0045884c()
{
	static tObject_0040ce21 report("Starting a new day?");
	g_0090be9c = (fn_0090be9c_type *)&g_0090bea0;
	g_008f5b98.fn_004315ee();
	g_008949a0.fn_00407a31("assets/specs", "shiplist.txt");
	g_008f5118.fn_00424cfa();
	g_0090be60 = new fn_00426e9b_Class;
	g_p0090bed4 = new fn_0090bed4_Object;
	g_0090be5c = 0;
	m10[0] = 1;
	m10[1] = 0;
	return true;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00458927 _$E42

// FUNCTION: STARFLEETOP 0x00458928
void fn_004587a5_Object::fn_00458928()
{
	g_0096e7c8.fn_0051d5d9();
	g_008f5118.fn_00424d0d();
	g_008949a0.mDeleteListMembers();
	g_008e1060.fn_00423831();
	fn_0045a720();
	if (g_0090be60)
	{
		fn_00426e9b_Class *object = g_0090be60;
		if (object)
		{
			object->fn_00426ecd();
			operator delete(object);
		}
		g_0090be60 = 0;
	}
	if (g_p0090bed4)
	{
		delete g_p0090bed4;
		g_p0090bed4 = 0;
	}
	g_008f5b98.fn_004316cf();
}

// FUNCTION: STARFLEETOP 0x004589a0
int fn_004587a5_Object::fn_004589a0()
{
	if (m01)
	{
		fn_0050c7c6();
		static tObject_0040ce21 report("Run Run NeverStop");
		float elapsed = g_0090bee0;
		tEntity *entity = g_008e1060.fn_0055f269();
		if (g_0090be5c)
		{
			tObject_0045565f **items = g_0090be5c->field_0x0;
			int count = g_0090be5c->field_0x4;
			for (int i = 0; i < count; i++)
			{
				if (items[i]->field_0x4)
					items[i]->dc_ComputeMovement(elapsed);
			}
		}
		while (entity)
		{
			tEntity *next = entity->fPrev;
			entity->vfunction6(elapsed);
			entity = next;
		}
		fn_0045a4f9();
		entity = g_008e1060.fn_0055f269();
		while (entity)
		{
			tEntity *next = entity->fPrev;
			if (!entity->fIsAlive)
			{
				tID id = entity->fID;
				if (entity->fClassification & 1)
				{
					static tObject_0040ce21 zap("Zapppp!");
					((tPhysicalEntity *)entity)->vfunction52();
				}
				int index = gObject_0092deb4->vfunction14(id);
				if (index != -1)
				{
					gObject_0092deb4->vfunction15(index);
					gObject_0092deb4->vfunction82(100, index);
				}
				g_008e1060.fn_004237b0(id);
				if (id == ((tObject_00525081 *)&g_008e1060)->fn_00525081())
					g_008e1060.mMarkIDasControledByPlayer(-1);
			}
			entity = next;
		}
	}
	return 0;
}

// The exit destructor of `zap`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00458b0a _$E45

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00458b0b _$E44

#include <memory>

#include "Source/network/tNetMsg_Header.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/c_008cc580.h"
#include "unsorted/fn_00432316_owner.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/fn_0045a0f1_owner.h"
#include "unsorted/fn_0045cb3f_vector.h"
#include "unsorted/fn_0045cb75_owner.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetMsg_kChangeHost.h"
#include "unsorted/tNetMsg_kPlayerInfo.h"
#include "unsorted/tNetMsg_kReadyPolling.h"
#include "unsorted/tNetMsg_kReadyToStart.h"
#include "unsorted/tNetMsg_kRejectPlayer.h"
#include "unsorted/tNetMsg_kSendDropInPlayerInfo.h"
#include "unsorted/tNetMsg_kSessionChat.h"
#include "unsorted/tNetMsg_kSetGameSpeed.h"
#include "unsorted/tNetMsg_kSetPlayerBPVLimit.h"
#include "unsorted/tNetMsg_kSetPlayerFleetInfo.h"
#include "unsorted/tNetMsg_kSetPlayerRace.h"
#include "unsorted/tNetMsg_kSetPlayerReady.h"
#include "unsorted/tNetMsg_kSetPlayerShipID.h"
#include "unsorted/tNetMsg_kSetPlayerTag.h"
#include "unsorted/tNetMsg_kSetPlayerTeam.h"
#include "unsorted/tNetMsg_kSetTurningAndFiringSpeed.h"
#include "unsorted/tNetMsg_kTractorChangeMessage.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tScrollText_Base.h"
#define TSTATE_MULTIPLAYER_OWN_ENTRY
#include "unsorted/tState_Multiplayer.h"


extern int g_0090bf74;
extern const char g_0079e5f8[];	// HYPOTHESIS: a color, as tScrollText_Base::vfunction7 takes one
extern c_008cc580 *g_008cc580;
extern fn_0045d3ad_Object g_0090bed8;
extern tScrollText_Base *g_0096908c;

void fn_00459a48(int command);
void fn_00459a74(int command);
void fn_004cbdae(const char *spec, int index, const char *name, const tString &value, tString &result);
tGameState *fn_0046a59a();
bool fn_0046a62d(char *name);

// MATCH-ONLY: the vector of ships with the constructor and the destructor its static object needs.
class fn_00458b0c_ships : public fn_0045cb3f_vector
{
public:
	explicit fn_00458b0c_ships(const std::allocator<char> &aAllocator = std::allocator<char>())
	{
		*(std::allocator<char> *)&m00 = aAllocator;
		_First = 0;
		_Last = 0;
		_End = 0;
	}
	~fn_00458b0c_ships() { fn_0045cb3f(); }
};

// MATCH-ONLY: an access declaration, so that the function below reaches tEntityMgr's protected
// host flag.
struct fn_00458b0c_access : public tEntityMgr
{
	tEntityMgr::fHost;
};

// Handles the network messages that have arrived. A message for an entity goes to that entity;
// the others set the players' and the game's state here.
// HYPOTHESIS: the symbol table takes it for a message's destructor, from the vtable stores of the
// inlined constructors; it is called on this class's object (0x0045a76a).
// FUNCTION: STARFLEETOP 0x00458b0c
int fn_004587a5_Object::fn_00458b0c()
{
	gNetControl.fn_00431708();
	static fn_00458b0c_ships ships;
	if (g_00842c3c <= 0)
		g_00842c3c = g_008cc580->fn_vtbl_18("Network", "SynchWait", 60) * 1000;
	if (g_0090bf78 > 0 && g_00842c3c > 0)
	{
		unsigned long now = ((fn_00432316_owner &)gNetControl).fn_00432316();
		if (now > g_0090bf78 + g_00842c3c)
		{
			m08 = 1;
			m12 = 1;
			g_0090bf78 = 0;
		}
	}

	const unsigned char *buffer;
	do
	{
		unsigned long size = 0;
		buffer = gNetControl.fn_004342eb(&size);
		if (buffer)
		{
			tNetMsg_Header header;
			buffer += header.mStreamFrom(buffer);

			fn_00459a48((char)header.field_10);
			fn_00459a74((char)header.field_10);

			if (!m10[0])
			{
				while (ships.size())
				{
					tNetMsg_kCreateShipFromSpec ship(*(ships._Last - 1));
					fn_0045b26e(&ship);
					ships.fn_0045cc0e(ships._Last - 1);
				}
			}

			if (header.field_14 >= 0)
			{
				tEntity *entity = g_008e1060.mFindID(header.field_14);
				if (entity)
				{
					entity->vfunction7((tObject_0041018e_arg *)&header, (int)buffer);
				}
				else if ((char)header.field_10 == 17)
				{
					tNetMsg_kTractorChangeMessage msg;
					msg.mStreamFrom(buffer);
					tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_004249d3(msg.fID);
					if (target && !(target->fClassification & 1))
					{
						target->vfunction39(header.field_14);
						g_0090be5c->dc_SplitClump(header.field_14, msg.fID, 0);
					}
				}
			}
			else
			{
				switch ((char)header.field_10)
				{
					case 106:
						m00 = 1;
						((fn_0045a0f1_owner *)this)->fn_0045a0f1();
						if (m12 != 1 || m08 != 1)
							g_0090bf78 = ((fn_00432316_owner &)gNetControl).fn_00432316();
						break;
					case 49:	// kReadyToStart
						{
							tNetMsg_kReadyToStart msg;
							msg.mStreamFrom(buffer);
							m0c++;
							((fn_0045a0f1_owner *)this)->fn_0045a0f1();
							if ((m12 != 1 || m08 != 1) && msg.field_0x4 == gNetControl.fn_00431c79())
								g_0090bf78 = ((fn_00432316_owner &)gNetControl).fn_00432316();
						}
						break;
					case 81:	// kSendMapInfo
						if (gNetControl.fn_004317c3())
						{
							tNetMsg_kSendDropInPlayerInfo msg;
							msg.mStreamFrom(buffer);
							fn_0045a112(msg.field_0x4);
						}
						break;
					case 57:	// kReadyPolling
						{
							if (m10[1] == 1)
								m10[1] = 0;
							tGameState *state = fn_0046a59a();
							tState_Namespace_Multiplayer::tState_Multiplayer *multiplayer = dynamic_cast<tState_Namespace_Multiplayer::tState_Multiplayer *>(state);
							if (multiplayer)
							{
								tNetMsg_kReadyPolling msg;
								msg.mStreamFrom(buffer);
								multiplayer->fn_004733f4(msg.field_0x4);
							}
						}
						break;
					case 50:	// kRejectPlayer
						{
							tNetMsg_kRejectPlayer msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_00431c42();
							fn_0046a62d(msg.fField4.mCharStr(0));
						}
						continue;	// MATCH-ONLY: with a break the end of case 55 is merged into this one, not the reverse
					case 48:	// kSessionChat
						{
							tNetMsg_kSessionChat msg;
							msg.mStreamFrom(buffer);
							tString text;
							gNetControl.fn_00433b8b(msg.fField4, msg.fFieldC, *(bool *)&msg.fField8, msg.fField34, &text);
							int *color = fn_00458780(msg.fField34);
							char line[0x51];
							text.mCopyCharStr(line, 0x50);
							g_0096908c->vfunction7(line, (long)color);
							if (m08)
							{
								tEntityShip *player = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
								if (player)
								{
									tCommunicationsOfficerSystem *officer = player->field_ad4->vfunction80();
									officer->fn_0043ae3e(4, text);
								}
							}
						}
						break;
					case 47:	// kPlayerInfo
						{
							tNetMsg_kPlayerInfo msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_00433033(msg.fField4, msg.fField8);
							gNetControl.fn_0043307e(msg.fField4, msg.fFieldC);
							gNetControl.fn_004330c9(msg.fField4, msg.fField10);
							gNetControl.fn_00432fcf(msg.fField4, msg.fField1C);
							gNetControl.fn_0043316c(msg.fField4, msg.fField20);
							gNetControl.fn_00433114(msg.fField4, msg.fField14, msg.fField18);
							gNetControl.fn_004331ba(msg.fField4, msg.fField24, msg.fField28, msg.fField2C, msg.fField34);
							gNetControl.fn_0043363a(msg.fField4, msg.fField30);
						}
						break;
					case 41:	// kSetPlayerReady
						{
							static tObject_0040ce21 marker("Set Gooooo!");
							tNetMsg_kSetPlayerReady msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_00432fcf(msg.fField4, msg.fField8);
						}
						break;
					case 43:	// kSetPlayerTeam
						{
							static tObject_0040ce21 marker("friends?");
							tNetMsg_kSetPlayerTeam msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_00433033(msg.field_0x4, msg.field_0x8);
						}
						break;
					case 44:	// kSetPlayerTag
						{
							static tObject_0040ce21 marker("tag");
							tNetMsg_kSetPlayerTag msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_0043307e(msg.field_0x4, msg.field_0x8);
						}
						break;
					case 52:	// kSetPlayerRace
					case 53:
						{
							static tObject_0040ce21 marker("where are you from?");
							tNetMsg_kSetPlayerRace msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_004330c9(msg.field_0x4, msg.field_0x8);
							if ((char)header.field_10 == 53)
								gNetControl.fn_004331ba(msg.field_0x4, msg.field_0xc, msg.field_0x10, msg.field_0x14, 1);
							else
								gNetControl.fn_004331ba(msg.field_0x4, msg.field_0xc, msg.field_0x10, msg.field_0x14, 0);
						}
						break;
					case 54:	// kSetPlayerBPVLimit
						{
							static tObject_0040ce21 marker("your points");
							tNetMsg_kSetPlayerBPVLimit msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_0043316c(msg.field_0x4, msg.field_0x8);
						}
						break;
					case 46:	// kSetPlayerFleetInfo
						{
							tNetMsg_kSetPlayerFleetInfo msg;
							msg.mStreamFrom(buffer);
							gNetControl.fn_00433114(msg.field_0x4, msg.field_0x8, msg.field_0xc);
						}
						break;
					case 40:	// kSelectMap
						{
							if (gObject_0090b730.fn_0060ca4f() == 2)
								gObject_0092deb4->vfunction114(1);
							static tObject_0040ce21 marker("Not there here!");
							fn_0045ac69(buffer);
							m10[0] = 0;
						}
						break;
					case 13:	// kCreateShipFromSpec
						if (!m10[0])
						{
							static tObject_0040ce21 marker("If you are not here you aren't even trying!");
							tNetMsg_kCreateShipFromSpec msg;
							msg.mStreamFrom(buffer);
							fn_0045b26e(&msg);
						}
						else
						{
							tNetMsg_kCreateShipFromSpec msg;
							msg.mStreamFrom(buffer);
							((fn_0045cb75_owner *)&ships)->fn_0045cb75((int)&msg);
						}
						break;
					case 10:	// kCreatePhysicalEntity
						{
							static tObject_0040ce21 marker("Pooop!");
							fn_0045ad95(buffer);
						}
						break;
					case 18:	// kEndGame
						{
							static tObject_0040ce21 marker("Timber!!!");
							gObject_0092deb4->vfunction78();
							g_0090bf74 = 0;
							g_008e1060.fn_00423831();
							int globalVolume = g_0084b47c->vfunction18();
							int musicVolume = g_0084b47c->vfunction25();
							int voiceVolume = g_0084b47c->vfunction20();
							g_008cc580->fn_vtbl_14("Sound", "GlobalVolume", globalVolume);
							g_008cc580->fn_vtbl_14("Sound", "MusicVolume", musicVolume);
							g_008cc580->fn_vtbl_14("Sound", "VoiceVolume", voiceVolume);
							gNetControl.fn_00431708();
							while (buffer)
								buffer = gNetControl.fn_004342eb(0);
							fn_0045a720();
							m01 = 0;
							m12 = 0;
							m08 = 0;
							m0c = 0;
							c_0046aa10_message message;
							message.id = 0x105;
							fn_0046aa2b(&message);
						}
						break;
					case 31:	// kSetGameSpeed
						{
							gNetControl.fn_004326a4();
							static tObject_0040ce21 marker("Red Light, Green Light");
							tNetMsg_kSetGameSpeed msg;
							msg.mStreamFrom(buffer);
							g_0090bed8.fn_0045d432((long)msg.fSpeed);
						}
						break;
					case 32:	// kSetTurnAndFireSpeed
						{
							static tObject_0040ce21 marker("Left,Right Left Right.... ");
							tNetMsg_kSetTurningAndFiringSpeed msg;
							msg.mStreamFrom(buffer);
							g_0090bed8.fn_0045d476(msg.field_0x4);
							g_0090bed8.fn_0045d4bb(msg.field_0x8);
						}
						break;
					case 55:	// kChangeHost
						{
							if (!m08)
								return 0;
							tNetMsg_kChangeHost msg;
							msg.mStreamFrom(buffer);
							tString text;
							c_0043127f_node *host = gNetControl.fn_004314f5(msg.field_0x8);
							if (host)
							{
								tString name(host->field_4);
								fn_004cbdae("MigrateHost", 0, "playerName", name, text);
							}
							g_0096908c->vfunction7(text.mCharStr(0), (long)g_0079e5f8);
							if (m08)
							{
								tEntityShip *player = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
								if (player)
								{
									tCommunicationsOfficerSystem *officer = player->field_ad4->vfunction80();
									officer->fn_0043ae3e(4, text);
								}
							}
							if (gNetControl.fn_00431c79() == msg.field_0x8)
							{
								gNetControl.fn_00434042();
								static_cast<fn_00458b0c_access &>(g_008e1060).fHost = kTrue;
								gObject_0096ed60.fn_0052c69f();
								for (tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev)
								{
									if (msg.field_0x4 == g_008e1060.fn_0042370f(entity->fID) && (entity->fClassification & 2) && !entity->fBelongsToHumanFleet)
										entity->vfunction16();
								}
								gObject_0096ed60.fn_0052c7cc((int32)0x100000, (int32)msg.field_0x4, (int32)msg.field_0x8, (int32)msg.field_0xc, (int32)0, (int32)0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
								gObject_0096ed60.fn_0052c7cc((int32)0x80000, (int32)msg.field_0x4, (int32)msg.field_0xc, (int32)0, (int32)0, (int32)0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
							}
						}
						break;
					case 61:	// kSetPlayerShipID
						{
							tNetMsg_kSetPlayerShipID msg;
							msg.mStreamFrom(buffer);
							g_008e1060.mMarkIDasControledByPlayer(msg.field_0x4);
						}
						break;
					case 60:	// kCreateMissionMap
						fn_0045bed7(buffer, size);
						gObject_0090b730.fn_0060cb1b();
						break;
					case 103:	// kSendVoice
						break;
					default:
						if (g_0090b670.m00 != 2)
							gObject_0096ed60.fn_0052b327(&header, buffer);
						break;
				}
			}
		}
	}
	while (buffer);
	return 0;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0dc _$E76

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0dd _$E75

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0de _$E74

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0df _$E73

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e0 _$E71

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e1 _$E70

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e2 _$E69

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e3 _$E68

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e4 _$E67

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e5 _$E66

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045a0e6 _$E65

// MATCH-ONLY: the atexit destructor of fn_00458b0c's static list of ships, which VC6 generates with
// no source line.
// FUNCTION: STARFLEETOP 0x0045a0e7 _$E64
