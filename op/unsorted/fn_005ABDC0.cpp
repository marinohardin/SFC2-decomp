// Unit:      unsorted/fn_005ABDC0.cpp
// Functions: 0x005abdc0 to 0x005abdc0, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tGetHexForUpdate.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005abdb4 _$E27
fn_004bd431_Object g_005abdb4_object;

// FUNCTION: STARFLEETOP 0x005abdc0
nAsyncMapProcedures::tGetHexForUpdate::tGetHexForUpdate() :
	field_44( tAddressMgr::Instance()->fn_005d2d7e() )
{
	fn_00718f10( 11, new tMemberCallback<tGetHexForUpdate,const nDataStore::tBuffer*>( this, fn_005abeeb ) );
	fn_00718f10( 12, new tMemberCallback<tGetHexForUpdate,const nDataStore::tBuffer*>( this, fn_005abfaa ) );
	fn_00719050();
}
