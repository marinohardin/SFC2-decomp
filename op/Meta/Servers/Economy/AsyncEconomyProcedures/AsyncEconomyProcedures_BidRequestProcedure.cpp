// Unit:      Meta/Servers/Economy/AsyncEconomyProcedures/AsyncEconomyProcedures_BidRequestProcedure.cpp
// Functions: 0x005a648e to 0x005a648e, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncEconomyProcedures__tBidRequest.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 29.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a6482 _$E17
fn_004bd431_Object g_005a6482_object;

// FUNCTION: STARFLEETOP 0x005a648e
nAsyncEconomyProcedures::tBidRequest::tBidRequest( void* relay ) :
	field_44( (int32)relay ),
	field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
	validate( relay );
	fn_00718f10( 3, new tMemberCallback<tBidRequest,const nDataStore::tBuffer*>( this, fn_005a65d7 ) );
	fn_00718f10( 4, new tMemberCallback<tBidRequest,const nDataStore::tBuffer*>( this, fn_005a66e1 ) );
	fn_00719050();
}
