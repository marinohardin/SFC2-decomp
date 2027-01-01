// Unit:      Meta/Servers/Economy/AsyncEconomyProcedures/AsyncEconomyProcedures_Initialize.cpp
// Functions: 0x005a6af5 to 0x005a6af5, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncEconomyProcedures__tInitialize.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 33.


#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a6ae9 _$E17
fn_004bd431_Object g_005a6ae9_object;





// FUNCTION: STARFLEETOP 0x005a6af5
nAsyncEconomyProcedures::tInitialize::tInitialize( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005a6bff ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005a6cb8 ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005a6dd4 ) );
	fn_00719050();
}
