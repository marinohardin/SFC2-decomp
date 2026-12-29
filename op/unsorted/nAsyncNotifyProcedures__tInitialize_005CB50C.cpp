// Unit:      unsorted/nAsyncNotifyProcedures__tInitialize_005CB50C.cpp
// Functions: 0x005cb50c to 0x005cb50c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/nAsyncNotifyProcedures__tInitialize.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the callback for message 0 is at 0x005ab2df, the address of
// nAsyncMapProcedures::tCreateBaseAIs's callback for message 0x19 (HYPOTHESIS: the linker folded
// two equal bodies); the cast reaches it under that name.
// FUNCTION: STARFLEETOP 0x005cb50c
nAsyncNotifyProcedures::tInitialize::tInitialize( void* param_1, void* relay ) :
	field_44( (int32)param_1 ),
	fpMyRelay( (fn_005cb5ec_class*)relay ),
	field_4c( tAddressMgr::Instance()->fn_005d2d7e() )
{
	typedef void (tInitialize::*iCallback)( const nDataStore::tBuffer* );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, (iCallback)&nAsyncMapProcedures::tCreateBaseAIs::fn_005ab2df ) );
	fn_00719050();
}
