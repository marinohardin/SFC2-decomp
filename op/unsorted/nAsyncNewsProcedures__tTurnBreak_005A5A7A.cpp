// Unit:      unsorted/nAsyncNewsProcedures__tTurnBreak_005A5A7A.cpp
// Functions: 0x005a5a7a to 0x005a5a7a, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncNewsProcedures__tTurnBreak.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005a5a7a
nAsyncNewsProcedures::tTurnBreak::tTurnBreak()
{
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005a5b55 ) );
	fn_00719050();
}
