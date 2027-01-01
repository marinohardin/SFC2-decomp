// Unit:      unsorted/fn_0056AF4F.cpp
// Functions: 0x0056af4f to 0x0056af4f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncDatabaseProcedure__tMakeBid.h"
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0056af43 _$E17
fn_004bd431_Object g_0056af43_object;

namespace nAsyncDatabaseProcedure
{

// MATCH-ONLY: callback 0x39 is a function tCreateBaseAIs registers too (0x005ab2df). HYPOTHESIS:
// the linker folded the two classes' identical handlers; the cast names the one the tree declares.
typedef void (tMakeBid::*tMakeBid_member)( const nDataStore::tBuffer* );

// FUNCTION: STARFLEETOP 0x0056af4f
tMakeBid::tMakeBid( tAsyncDatabase* pAsyncDatabase )
	: tAsyncDatabaseProcedure( pAsyncDatabase ),
	m_48( tAddressMgr::Instance()->GetCharacterRelayAddress() ),
	m_4c( tAddressMgr::Instance()->fn_005d2d7e() )
{
	fn_00718f10( 0x38, new tMemberCallback<tMakeBid,const nDataStore::tBuffer*>( this, fn_0056b097 ) );
	fn_00718f10( 0x39, new tMemberCallback<tMakeBid,const nDataStore::tBuffer*>( this, reinterpret_cast<tMakeBid_member>( &nAsyncMapProcedures::tCreateBaseAIs::fn_005ab2df ) ) );
	fn_00719050();
}

}
