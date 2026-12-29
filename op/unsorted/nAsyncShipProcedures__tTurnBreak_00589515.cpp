// Unit:      unsorted/nAsyncShipProcedures__tTurnBreak_00589515.cpp
// Functions: 0x00589515 to 0x00589515, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncShipProcedures__tTurnBreak.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x00589515
nAsyncShipProcedures::tTurnBreak::tTurnBreak( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_00589610 ) );
	fn_00719050();
}
