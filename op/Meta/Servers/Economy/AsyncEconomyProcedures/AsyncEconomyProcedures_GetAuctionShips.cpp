// Unit:      Meta/Servers/Economy/AsyncEconomyProcedures/AsyncEconomyProcedures_GetAuctionShips.cpp
// Functions: 0x005a67bd to 0x005a67bd, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncEconomyProcedures__tGetAuctionShips.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 29.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a67b1 _$E17
fn_004bd431_Object g_005a67b1_object;



// FUNCTION: STARFLEETOP 0x005a67bd
nAsyncEconomyProcedures::tGetAuctionShips::tGetAuctionShips( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 2, new tMemberCallback<tGetAuctionShips,const nDataStore::tBuffer*>( this, fn_005a68dc ) );
	fn_00718f10( 3, new tMemberCallback<tGetAuctionShips,const nDataStore::tBuffer*>( this, fn_005a69cb ) );
	fn_00719050();
}
