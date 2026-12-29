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

// FUNCTION: STARFLEETOP 0x005cfed3
tSecurityCtlrS::tSecurityCtlrS() :
	m04( new tVerification ),
	m18( new tHeartbeatTimer )
{
	m1c = new tMemberCallback<tSecurityCtlrS,int32u>( this, fn_005d0362 );
}
