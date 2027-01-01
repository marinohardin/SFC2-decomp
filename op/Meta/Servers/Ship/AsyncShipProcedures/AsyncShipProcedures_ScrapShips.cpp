// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_ScrapShips.cpp
// Functions: 0x00588d2b to 0x00588d2b, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncShipProcedures__tScrapShips.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 30.

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00588d1f _$E17
fn_004bd431_Object g_00588d1f_object;


// FUNCTION: STARFLEETOP 0x00588d2b
nAsyncShipProcedures::tScrapShips::tScrapShips( void* relay ) :
	field_44( (int32)relay )
{
	validate( relay );
	fn_00718f10( 9, new tMemberCallback<tScrapShips,const nDataStore::tBuffer*>( this, fn_00588e23 ) );
	fn_00719050();
}
