// Unit:      Meta/Servers/News/AsyncNewsProcedures/AsyncNewsProcedures_Initialize.cpp
// Functions: 0x005a5593 to 0x005a5593, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncNewsProcedures__tInitialize.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 37.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a5587 _$E17
fn_004bd431_Object g_005a5587_object;










// FUNCTION: STARFLEETOP 0x005a5593
nAsyncNewsProcedures::tInitialize::tInitialize( void* relay ) :
	fRelay( relay )
{
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005a5677 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005a5774 ) );
	fn_00719050();
}
