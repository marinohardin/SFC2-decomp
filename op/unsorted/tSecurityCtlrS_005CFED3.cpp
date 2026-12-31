// Unit:      unsorted/tSecurityCtlrS_005CFED3.cpp
// Functions: 0x005cfed3 to 0x005cfed3, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/tSecurityCtlrS.h"

// The callback constructor is inlined in the constructor below.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>(
	tnMemberClass* pMemberClass, iMemberFunction pMemberFunction )
	: fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction )
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cfeb7
void fn_005cfeb7()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global copied at startup from the one at 0x00873724; the type of both is not known.
extern int g_00873724;
// FUNCTION: STARFLEETOP 0x005cfec8
int g_00c388c8 = g_00873724;

// FUNCTION: STARFLEETOP 0x005cfed3
tSecurityCtlrS::tSecurityCtlrS() :
	m04( new tVerification ),
	m18( new tHeartbeatTimer )
{
	m1c = new tMemberCallback<tSecurityCtlrS,int32u>( this, fn_005d0362 );
}
