// Unit:      Meta/Servers/News/AsyncNewsProcedures/AsyncNewsProcedures_AcceptNews.cpp
// Functions: 0x005a529e to 0x005a529e, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncNewsProcedures__tAcceptNews.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 36.














// FUNCTION: STARFLEETOP 0x005a529e
nAsyncNewsProcedures::tAcceptNews::tAcceptNews( void* ctlr ) :
	field_44( (int32)ctlr )
{
	validate( ctlr );
	fn_00718f10( 3, new tMemberCallback<tAcceptNews,const nDataStore::tBuffer*>( this, fn_005a53bd ) );
	fn_00718f10( 4, new tMemberCallback<tAcceptNews,const nDataStore::tBuffer*>( this, fn_005a549b ) );
	fn_00719050();
}
