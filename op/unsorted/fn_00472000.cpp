// Functions of page 0x00472000 with no unit or class evidence; original file unknown.
// Unit:      unsorted/fn_00472000.cpp

#include "unsorted/C_004729a6.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tState_Multiplayer.h"
#include "Tiger/tstringtag.h"

void fn_004be461();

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

}	// namespace tState_Namespace_Multiplayer
