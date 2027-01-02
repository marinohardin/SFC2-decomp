// Functions of page 0x00472000 with no unit or class evidence; original file unknown.
// Unit:      unsorted/fn_00472000.cpp

#include "unsorted/C_004729a6.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tState_Multiplayer.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_00424d28_class.h"
#include "Tiger/tgStrMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSetPlayerFleetInfo.h"
#include <string>
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/fn_004321ef_owner.h"
#include "unsorted/fn_004321f9_owner.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/tObject_0040ce21.h"

const char *fn_0060e0cf( short aIndex );
C_0060e11e *fn_0060e11e();

// HYPOTHESIS: six control numbers, one for each of a player's ships.
extern long g_00848530[6];
// HYPOTHESIS: control numbers, two for each of the six players.
extern long g_008484a0[6];
extern long g_008484e8[6];
extern long g_008484b8[6];
extern long g_00848560[6];
// HYPOTHESIS: the global string manager; 0x00424d46 is called on it as a fn_00424d28_class.
extern tStrMgrCore g_008f5118;

void fn_004be461();
long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d348d( long arg1 );
void fn_004d34c5( int id, bool enable );
bool fn_004d31ed( const char *name, int arg, void *p, int width, int height );
void fn_004d3331( const char *name );
// HYPOTHESIS: the table handed to fn_004d31ed with the vessel library's name; its type is not known.
extern char g_00848100[];
char *__stdcall fn_00473194( tState_Namespace_Multiplayer::tState_Multiplayer *param_1 );
int __stdcall FUN_00473141( tState_Namespace_Multiplayer::tState_Multiplayer *param_1 );
long __stdcall FUN_00473792( long param_1 );

// HYPOTHESIS: slot 1 of a tValueI<tString> takes a string (0x00472deb passes a copy of one).
class fn_00472deb_value
{
public:
	virtual void vfunction1();
	virtual void vfunction2( const tString &value );	// slot 1
};

namespace tState_Namespace_Multiplayer
{

// HYPOTHESIS: the ten bytes copied from the session record; their members are not known.
struct fn_00472136_block
{
	char m[10];
};

// FUNCTION: STARFLEETOP 0x00472136
void tState_Multiplayer::fn_00472136()
{
	char *session = gNetControl.fn_00432cea();
	if (session)
	{
		*(fn_00472136_block *)field_14 = *(fn_00472136_block *)(session + 0xe0);
		fn_00472356();
	}
}

// HYPOTHESIS: takes over the session's settings and shows them: the players, the name, the script
// and the game speed.
// FUNCTION: STARFLEETOP 0x00472161
void tState_Multiplayer::fn_00472161()
{
	char *session = gNetControl.fn_00432cea();
	if (session)
	{
		*(fn_004309ad_Object *)field_14 = *(fn_004309ad_Object *)(session + 0xe0);
		tString text;
		short players = *(short *)(session + 0xde);
		text.mAppendInt32s(players, 1);
		text += "/";
		field_2208 = *(short *)(session + 0xdc);
		text.mAppendInt32s(field_2208, 1);
		field_cf8 = text;
		if (((fn_004309ad_Object *)field_14)->m_0 != field_21cc)
		{
			{
				tString title(session + 4);
				field_c78 = title;
			}
			field_2200 = 0x1fe;
			const char *name = fn_0060e0cf(((fn_004309ad_Object *)field_14)->m_0);
			if (name)
			{
				field_21d4 = name;
				C_0060e11e *script = fn_0060e11e();
				if (script)
				{
					field_2204 = *(int *)&script->m_48[0x68 - 0x48];
					{
						tString scenario(((const std::string *)script->m_14)->c_str());
						field_cb8 = scenario;
					}
					field_2200 = *(int *)&script->m_48[0x84 - 0x48];
				}
			}
			field_21cc = ((fn_004309ad_Object *)field_14)->m_0;
			text = "";
			text.mAppendInt32s(((fn_004309ad_Object *)field_14)->m_3, 1);
			field_d38 = text;
			((fn_0045d3ad_Object *)&g_0090bed8)->fn_0045d432(field_d38.m18.mGetInt32s());
			int level = ((fn_004309ad_Object *)field_14)->m_4;
			if (level == 3)
				level = 4;
			gObject_0090b730.fn_0060ca83(level);
		}
	}
}

// MATCH-ONLY: 0x00473194 ignores the object 0x00472356 and 0x00472a94 call it on, and other units
// declare it as a plain function; this makes a member of it, so that the call uses this and this
// keeps its register.
typedef char *( tState_Multiplayer::*fn_00472a94_method )( tState_Multiplayer * );
inline fn_00472a94_method fn_00472a94_member( char *( __stdcall *function )( tState_Multiplayer * ) )
{
    union
    {
        char *( __stdcall *function )( tState_Multiplayer * );
        fn_00472a94_method member;
    } cast;
    cast.function = function;
    return cast.member;
}

// HYPOTHESIS: gathers the session's settings, the players and the names of their ships into the
// record gObject_0090b730 keeps.
// FUNCTION: STARFLEETOP 0x00472356
void tState_Multiplayer::fn_00472356()
{
	C_00472518 record;
	record.m_00 = ((fn_004309ad_Object *)field_14)->m_0;
	record.m_04 = ((fn_004309ad_Object *)field_14)->m_2;
	record.m_08 = ((fn_004309ad_Object *)field_14)->m_6;
	record.m_100 = *(int *)&field_1f78[8];
	for (int i = 0; i < 6; i++)
	{
		record.m_134[i] = i;
		record.m_10[i] = field_98[i];
		if (fn_004d338b(g_008484a0[i]) == 1)
			record.m_104[i] = fn_004d338b(g_008484e8[i]);
		else
			record.m_104[i] = 0;
		if (record.m_104[i] == 0)
		{
			record.m_11c[i] = -2;
			record.m_14c[i] = 0;
		}
		else
		{
			record.m_11c[i] = ((int *)&field_14[0x24])[i];
			record.m_14c[i] = ((int *)field_8d8)[i];
			C_004729a6_ship *ships = (C_004729a6_ship *)(this->*fn_00472a94_member(fn_00473194))((tState_Multiplayer *)i);
			if (ships)
			{
				unsigned int j = 0;
				int count = 0;
				do
				{
					if (ships[j].m_00)
					{
						record.m_164[i * 3 + count] = ships[j].m_08;
						record.m_434[i * 3 + count] = ships[j].m_30;
						count++;
					}
					j++;
				} while (j < 6 && count < record.m_14c[i]);
			}
		}
	}
	gObject_0090b730.fn_0060c883(record);
}

}	// namespace tState_Namespace_Multiplayer

// FUNCTION: STARFLEETOP 0x00472518
C_00472518::C_00472518()
{
}

// FUNCTION: STARFLEETOP 0x00472581
C_00472518::~C_00472518()
{
}

namespace tState_Namespace_Multiplayer
{

// MATCH-ONLY: 0x00473792 ignores the object 0x004725e5 loads into ecx for it, as 0x00473194 does.
typedef long ( tState_Multiplayer::*fn_004725e5_method )( long );
inline fn_004725e5_method fn_004725e5_member( long ( __stdcall *function )( long ) )
{
    union
    {
        long ( __stdcall *function )( long );
        fn_004725e5_method member;
    } cast;
    cast.function = function;
    return cast.member;
}

// HYPOTHESIS: a player's control was used: 0 adds a computer player's team under the first name
// that no team has, 1 removes the team the player's name belongs to.
// FUNCTION: STARFLEETOP 0x004725e5
void tState_Multiplayer::fn_004725e5( int param_1 )
{
    int index = param_1 - 0x1001a;
    switch (fn_004d338b(param_1)) {
    case 0:
        {
            tStringGroupTag tag("AIPlayers");
            tString name;
            for (int i = 0; i < 5; i++) {
                name = tag.mGetString(i);
                std::vector<C_004729a6 *>::iterator it = fn_0060cac6_teams(gObject_0090b730.m_08).begin();
                for (;;) {
                    if (it == fn_0060cac6_teams(gObject_0090b730.m_08).end())
                        goto free_name;
                    C_004729a6 *team = *it;
                    if (team->m_00 == name)
                        break;
                    it++;
                }
            }
free_name:
            int number = gNetControl.fn_00433f5c(name.mCharStr(0));
            int player = number - 1;
            C_004729a6 *team = new C_004729a6;
            team->m_00 = name;
            team->m_28[0] = 0;
            team->m_2c = FUN_0047378b(player);
            team->m_34 = 0;
            team->m_30 = (this->*fn_004725e5_member(FUN_00473792))(g_008484b8[player]);
            // MATCH-ONLY: push_back is reached through the folded copy claimed at 0x00571a69.
            ((fn_00571a58_owner *)&gObject_0090b730.m_08)->fn_00571a69((int)&team);
            fn_004d348d(g_00848560[0]);
            ((fn_004321ef_owner *)&gNetControl)->fn_004321ef(((fn_004321f9_owner *)&gNetControl)->fn_004321f9() + 1);
        }
        break;
    case 1:
        {
            static tObject_0040ce21 marker("Robot");
            std::vector<C_004729a6 *> &teams = fn_0060cac6_teams(gObject_0090b730.m_08);
            std::vector<C_004729a6 *>::iterator it;
            for (it = teams.begin(); it != teams.end(); it++) {
                C_004729a6 *team = *it;
                if (field_98[index] == team->m_00) {
                    gNetControl.fn_00433fca(((int *)&field_14[0xc])[index]);
                    delete team;
                    // MATCH-ONLY: the folded copy of erase is claimed under this element type.
                    ((std::vector<void *> *)&gObject_0090b730.m_08)->erase((void **)it);
                    field_98[index] = tString("");
                    fn_004d33a8(0x10037 + index, 0);
                    gObject_0092deb4->vfunction17(((int *)&field_14[0xc])[index]);
                    break;
                }
            }
            *(int *)&field_1f78[0xc] = 0;
            fn_004d33a8(0x1003d, 0);
            for (int control = 0x10037; control <= 0x1003c; control++)
                fn_004d33a8(control, 0);
            for (unsigned int i = 0; i < 6; i++)
                fn_00472deb((char *)&field_1fa4_entries[i], i);
            fn_0047339f();
            ((fn_004321ef_owner *)&gNetControl)->fn_004321ef(((fn_004321f9_owner *)&gNetControl)->fn_004321f9() - 1);
        }
        break;
    }
}

}	// namespace tState_Namespace_Multiplayer

// FUNCTION: STARFLEETOP 0x004728e1
C_004729a6::C_004729a6()
    : m_2c(0), m_34(0), m_38(0)
{
}

// FUNCTION: STARFLEETOP 0x0047292b
C_004729a6_ship::C_004729a6_ship()
    : m_00(false), m_04(-1), m_08(""), m_30("")
{
}

// FUNCTION: STARFLEETOP 0x0047296f
C_004729a6_ship::~C_004729a6_ship()
{
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004729a5 _$E24

// FUNCTION: STARFLEETOP 0x004729a6
C_004729a6::~C_004729a6()
{
}

namespace tState_Namespace_Multiplayer
{

// HYPOTHESIS: a member of tState_Multiplayer (it sets the tValueI<tString> at +0x938).
// FUNCTION: STARFLEETOP 0x004729e5
void tState_Multiplayer::fn_004729e5( char *spec, long index )
{
    fn_004be461();
    tStringGroupTag tag(spec);
    field_938 = tag.mGetString(index);
}

// HYPOTHESIS: a member of tState_Multiplayer, as 0x004729e5.
// FUNCTION: STARFLEETOP 0x00472a28
void tState_Multiplayer::fn_00472a28( const char *name )
{
    fn_004be461();
    tString value(name);
    field_938 = value;
}

}	// namespace tState_Namespace_Multiplayer

// HYPOTHESIS: the net control at 0x008f5b98.
extern tNetControl g_008f5b98;

// FUNCTION: STARFLEETOP 0x00472a84
bool fn_00472a84()
{
	return g_008f5b98.fn_00432470() ? true : false;
}

namespace tState_Namespace_Multiplayer
{

// FUNCTION: STARFLEETOP 0x00472a94
int tState_Multiplayer::fn_00472a94( int param_1 )
{
    C_004729a6_ship *ships = (C_004729a6_ship *)(this->*fn_00472a94_member(fn_00473194))((tState_Multiplayer *)param_1);
    int total = 0;
    for (unsigned int i = 0; i < 6; i++) {
        if (ships == 0)
            break;
        if (fn_004d338b(g_00848530[i])) {
            char *name = ships[i].m_08.mCharStr();
            if (ships[i].m_08.mStrLen()) {
                total += gObject_0092deb4->vfunction36(name);
                total += ((int (*)[6])field_d94)[param_1][i];
            }
        }
    }
    return total;
}

// MATCH-ONLY: 0x00473141 ignores the object 0x00472b2b loads into ecx for it, as 0x00473194 does.
typedef int ( tState_Multiplayer::*fn_00472b2b_method )( tState_Multiplayer * );
inline fn_00472b2b_method fn_00472b2b_member( int ( __stdcall *function )( tState_Multiplayer * ) )
{
    union
    {
        int ( __stdcall *function )( tState_Multiplayer * );
        fn_00472b2b_method member;
    } cast;
    cast.function = function;
    return cast.member;
}

// HYPOTHESIS: sends a player's fleet cost to the others.
// FUNCTION: STARFLEETOP 0x00472b2b
void tState_Multiplayer::fn_00472b2b( int param_1 )
{
    int total = fn_00472a94(param_1);
    if (*(int *)&field_1f78[0xc] && param_1 == *(int *)&field_1f78[0xc]) {
        char *entry = 0;
        fn_00472e88(&entry, param_1);
        if (entry)
            *(int *)(entry + 0x34) = total;
    }
    tNetMsg_kSetPlayerFleetInfo msg;
    msg.field_0x4 = ((int *)&field_14[0xc])[param_1];
    msg.field_0x8 = (this->*fn_00472b2b_member(FUN_00473141))((tState_Multiplayer *)param_1);
    msg.field_0xc = total;
    gNetControl.mQueueMsg(&msg, 0x2e, -1, -1.0);
}

// FUNCTION: STARFLEETOP 0x00472ba9
void tState_Multiplayer::fn_00472ba9( int param_1 )
{
    C_004729a6_ship *ships = (C_004729a6_ship *)fn_00473194((tState_Multiplayer *)param_1);
    unsigned int i = 5;
    do {
        if (!ships[i].m_00) {
            if (param_1 == *(int *)&field_1f78[8])
                gObject_0092deb4->vfunction15(i);
            else
                gObject_0092deb4->vfunction16(((int *)&field_14[0xc])[param_1], i);
            for (unsigned int j = i; j < 5; j++) {
                unsigned int next = j + 1;
                ships[j].m_00 = ships[next].m_00;
                ships[j].m_04 = ships[next].m_04;
                ships[j].m_08 = ships[next].m_08;
                ships[j].m_30 = ships[next].m_30;
                ((int (*)[6])field_d94)[param_1][j] = ((int (*)[6])field_d94)[param_1][next];
            }
            ships[5].m_00 = false;
            ships[5].m_04 = -1;
            ships[5].m_08 = "";
            ships[5].m_30 = "";
            ((int (*)[6])field_d94)[param_1][5] = 0;
        }
    } while (i-- != 0);
    if ((fn_004d338b(0x1003d) == 0 && param_1 == *(int *)&field_1f78[8])
        || (fn_004d338b(0x1003d) == 1 && param_1 == *(int *)&field_1f78[0xc]))
        fn_00472ce4((tState_Multiplayer *)param_1);
}

// MATCH-ONLY: calling 0x00473194 as a member, as 0x00472a94 does, keeps this in edi.
// FUNCTION: STARFLEETOP 0x00472ce4
void tState_Multiplayer::fn_00472ce4( tState_Multiplayer *param_1 )
{
    C_004729a6_ship *entries = (C_004729a6_ship *)(this->*fn_00472a94_member(fn_00473194))(param_1);
    for (unsigned int i = 0; i < 6; i++)
        fn_00472deb((char *)&entries[i], i);
}

// FUNCTION: STARFLEETOP 0x00472d0e
void tState_Multiplayer::fn_00472d0e( char *entry, unsigned int i )
{
    C_004729a6_ship *ship = (C_004729a6_ship *)entry;
    ship->m_00 = true;
    ship->m_08 = field_e64.m_0c[field_e64.m_100c].m_pad;
    ship->m_04 = field_e64.m_08;
    ship->m_30 = *((fn_00424d28_class *)&g_008f5118)->fn_00424d46(ship->m_08.mCharStr());
    fn_00472deb(entry, i);
    if (fn_004d338b(0x1003d) == 0) {
        gObject_0092deb4->vfunction3(field_e64.m_0c[field_e64.m_100c].m_pad, field_e64.m_08, i, 0, 0);
        gObject_0092deb4->vfunction99(i, 0, 0, 1);
        gObject_0092deb4->vfunction20(ship->m_30, i);
    } else {
        gObject_0092deb4->vfunction112(((int *)&field_14[0xc])[*(int *)&field_1f78[0xc]], i, ship->m_04,
            &ship->m_08, &ship->m_30);
    }
}

// FUNCTION: STARFLEETOP 0x00472deb
void tState_Multiplayer::fn_00472deb( char *entry, unsigned int i )
{
    C_004729a6_ship *ship = (C_004729a6_ship *)entry;
    field_978[i] = ship->m_08;
    fn_004d33a8(g_00848530[i], ship->m_00);
    fn_004d34c5(g_00848530[i], ship->m_04 == -1);
    ((fn_00472deb_value *)&field_af8[i])->vfunction2(tString(ship->m_30));
}

// HYPOTHESIS: finds the team description named as a player's field_98 value in the vector of
// gObject_0090b730; stores it through the first argument (0 when there is none) and returns its index.
// FUNCTION: STARFLEETOP 0x00472e88
int tState_Multiplayer::fn_00472e88( char **param_1, int param_2 )
{
    tString name(field_98[param_2]);
    C_004729a6 **team = (C_004729a6 **)param_1;
    unsigned int i;
    if (name.mStrLen()) {
        for (i = 0; i < fn_0060cac6_teams(gObject_0090b730.m_08).size(); i++) {
            *team = fn_0060cac6_teams(gObject_0090b730.m_08)[i];
            if ((*team)->m_00 == name)
                goto done;
        }
    }
    i = -1;
    *team = 0;
done:
    return i;
}

// HYPOTHESIS: shows the vessel library for a ship class; the two controls are enabled when exactly
// one ship of the list passes 0x00473049. fn_004d3331 returns a flag, which its header declares void.
// FUNCTION: STARFLEETOP 0x00472f2e
void tState_Multiplayer::fn_00472f2e( int param_1 )
{
    field_0c = (int)"VesselLibrary";
    if (!((bool (*)( const char * ))fn_004d3331)("VesselLibrary"))
        fn_004d31ed((const char *)field_0c, 0, g_00848100, 640, 480);
    field_d90 = param_1;
    tShipUI *p = &field_e64;
    // MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
    void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
    (p->*f)(gObject_0092deb4->vfunction39(), field_d90, (int)"HULL_TEMPLATE", field_0c);
    int count = 0;
    do {
        if (fn_00473049(&p->m_0c[p->m_100c]))
            count++;
        p->fn_004cd2f6();
    } while (field_e64.m_100c != 0);
    fn_004d34c5(0x1004e, count == 1);
    fn_004d34c5(0x1004f, count == 1);
    while (!fn_00473049(&p->m_0c[p->m_100c]))
        p->fn_004cd2f6();
    p->fn_004cd739();
}

}	// namespace tState_Namespace_Multiplayer
