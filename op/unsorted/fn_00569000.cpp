// Unit:      unsorted/fn_00569000.cpp
// Functions: 0x005693f4 to 0x005693f4, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_TradeInShip.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005693e8 _$E24
fn_004bd431_Object g_005693e8_object;

namespace nAsyncDatabaseProcedure
{

// FUNCTION: STARFLEETOP 0x005693f4
tTradeInShip::tTradeInShip( tAsyncDatabase* pAsyncDatabase )
	: tAsyncDatabaseProcedure( pAsyncDatabase ),
	m_48( tAddressMgr::Instance()->GetCharacterRelayAddress() ),
	m_c4( false )
{
	fn_00718f10( 0xc, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_00569573 ) );
	fn_00718f10( 0xd, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_0056964b ) );
	fn_00718f10( 0xe, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_00569abd ) );
	fn_00719050();
}

}
