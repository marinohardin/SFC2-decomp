// Unit:      Meta/Servers/News/AsyncNewsProcedures/AsyncNewsProcedures_RequestNews.cpp
// Functions: 0x005a57b8 to 0x005a57b8, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncNewsProcedures__tRequestNews.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 38.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a57ac _$E24
fn_004bd431_Object g_005a57ac_object;












// FUNCTION: STARFLEETOP 0x005a57b8
nAsyncNewsProcedures::tRequestNews::tRequestNews( void* ctlr ) :
	field_44( (int32)ctlr )
{
	validate( ctlr );
	fn_00718f10( 2, new tMemberCallback<tRequestNews,const nDataStore::tBuffer*>( this, fn_005a58d7 ) );
	fn_00718f10( 3, new tMemberCallback<tRequestNews,const nDataStore::tBuffer*>( this, fn_005a59a1 ) );
	fn_00719050();
}
