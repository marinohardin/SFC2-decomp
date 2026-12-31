// Unit:      unsorted/fn_00568F83.cpp
// Functions: 0x00568f83 to 0x00568f83, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncDatabaseProcedure__tStoreShips.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00568f77 _$E24
fn_004bd431_Object g_00568f77_object;

namespace nAsyncDatabaseProcedure
{

// FUNCTION: STARFLEETOP 0x00568f83
tStoreShips::tStoreShips( tAsyncDatabase* pAsyncDatabase )
	: tAsyncDatabaseProcedure( pAsyncDatabase ), m_94( 0 )
{
	m_48 = tAddressMgr::Instance()->GetCharacterRelayAddress().Get();
	fn_00718f10( 8, new tMemberCallback<tStoreShips,const nDataStore::tBuffer*>( this, fn_005690e4 ) );
	fn_00718f10( 9, new tMemberCallback<tStoreShips,const nDataStore::tBuffer*>( this, fn_005692ff ) );
	fn_00719050();
}

}
