// Unit:      unsorted/fn_005AA5DD.cpp
// Functions: 0x005aa5dd to 0x005aa5dd, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tCorrectBaseAIBug.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005aa5d1 _$E17
fn_004bd431_Object g_005aa5d1_object;

// FUNCTION: STARFLEETOP 0x005aa5dd
nAsyncMapProcedures::tCorrectBaseAIBug::tCorrectBaseAIBug( tMapRelayS* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr )
{
	fn_00718f10( 0x1d, new tMemberCallback<tCorrectBaseAIBug,const nDataStore::tBuffer*>( this, fn_005aa70d ) );
	fn_00718f10( 0x1e, new tMemberCallback<tCorrectBaseAIBug,const nDataStore::tBuffer*>( this, fn_005aa7e8 ) );
	fn_00718f10( 0x1f, new tMemberCallback<tCorrectBaseAIBug,const nDataStore::tBuffer*>( this, fn_005aabeb ) );
	fn_00718f10( 0x20, new tMemberCallback<tCorrectBaseAIBug,const nDataStore::tBuffer*>( this, fn_005aaca2 ) );
	fn_00718f10( 0x21, new tMemberCallback<tCorrectBaseAIBug,const nDataStore::tBuffer*>( this, fn_005aadda ) );
	fn_00719050();
}
