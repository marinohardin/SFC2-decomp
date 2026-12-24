// Functions of page 0x00472000 with no unit or class evidence; original file unknown.
// Unit:      unsorted/fn_00472000.cpp

#include "unsorted/C_004729a6.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tState_Multiplayer.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: six control numbers, one for each of a player's ships.
extern long g_00848530[6];

void fn_004be461();
long fn_004d338b( long arg1 );
char *__stdcall fn_00473194( tState_Namespace_Multiplayer::tState_Multiplayer *param_1 );

// FUNCTION: STARFLEETOP 0x00472518
C_00472518::C_00472518()
{
}

// FUNCTION: STARFLEETOP 0x00472581
C_00472518::~C_00472518()
{
}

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

// MATCH-ONLY: 0x00473194 ignores the object 0x00472a94 calls it on, and other units declare it as a
// plain function; this makes a member of it, so that the call uses this and this keeps its register.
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

}	// namespace tState_Namespace_Multiplayer
