// Unit:      unsorted/nAsyncTimeProcedures__tCauseTurnBreak_005C57E1.cpp
// Functions: 0x005c57e1 to 0x005c57e1, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncTimeProcedures__tCauseTurnBreak.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005c57e1
nAsyncTimeProcedures::tCauseTurnBreak::tCauseTurnBreak( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 4, new tMemberCallback<tCauseTurnBreak,const nDataStore::tBuffer*>( this, fn_005c5870 ) );
	fn_00719050();
}
