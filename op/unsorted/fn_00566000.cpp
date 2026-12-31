// Unit:      unsorted/fn_00566000.cpp
// Functions: 0x005661d8 to 0x005661d8, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tMoveRequest.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_0056682f_owner.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005661cc _$E24
fn_004bd431_Object g_005661cc_object;

namespace nAsyncDatabaseProcedure
{

// MATCH-ONLY: the second callback (0x0056682f) is claimed under a placeholder class, so its
// address is cast to this class's callback type.
// FUNCTION: STARFLEETOP 0x005661d8
tMoveRequest::tMoveRequest( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x2f, new tMemberCallback<tMoveRequest,const nDataStore::tBuffer*>( this, fn_005662ec ) );
	fn_00718f10( 0x30, new tMemberCallback<tMoveRequest,const nDataStore::tBuffer*>( this,
		reinterpret_cast<void (tMoveRequest::*)( const nDataStore::tBuffer* )>( &fn_0056682f_owner::fn_0056682f ) ) );
	fn_00719050();
}

}
