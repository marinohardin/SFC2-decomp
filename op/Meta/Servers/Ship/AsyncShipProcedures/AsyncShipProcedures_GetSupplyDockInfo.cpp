// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_GetSupplyDockInfo.cpp
// Functions: 0x00587af1 to 0x00587d2d, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tGetSupplyDockInfo.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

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

// The empty lines keep the validate below on the original's line 32.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00587ae5 _$E17
fn_004bd431_Object g_00587ae5_object;

// FUNCTION: STARFLEETOP 0x00587af1
nAsyncShipProcedures::tGetSupplyDockInfo::tGetSupplyDockInfo( void* relay ) : field_44( relay )
{
	validate( relay );
	fn_00718f10( 5, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_00587c36 ) );
	fn_00718f10( 6, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_00587d2d ) );
	fn_00718f10( 7, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_00587eac ) );
	fn_00719050();
}
// FUNCTION: STARFLEETOP 0x00587bdf
// FUNCTION: STARFLEETOP 0x00587bfb
nAsyncShipProcedures::tGetSupplyDockInfo::~tGetSupplyDockInfo()
{
}

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/tAddressMgr.h"

using nException::tBaseException;

// Defined in unsorted/fn_0053D691.cpp.
template<> std::vector< nDatabase::tID >::~vector();

// HYPOTHESIS: the callback for the request: asks the character relay for the character it names.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x0055e877,
// 0x00719490).
// FUNCTION: STARFLEETOP 0x00587c36
void nAsyncShipProcedures::tGetSupplyDockInfo::fn_00587c36( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	if( ( (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() ).IsValid() )
	{
		nStoredProcedureArguments::tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877(), false );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 8, &request );
	}
	else
	{
		fn_00588050();
	}
}

// The blank lines keep the validate below on the original's line 100.

// HYPOTHESIS: the callback for the character: asks the database for the ships of its ship caches.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490); fn_0042a480_object is the placeholder for tClientCharacter.
// FUNCTION: STARFLEETOP 0x00587d2d
void nAsyncShipProcedures::tGetSupplyDockInfo::fn_00587d2d( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	if( !( (tBaseException&)response ).tBaseException::GetFile() )
	{
		tClientCharacter* character = response.fn_00553d1a();
		std::vector< nDatabase::tID > shipIDs;
		validate( character )
		else
		{
			( (fn_0042a480_object*)character )->FUN_0042ab25( shipIDs );
			if( !shipIDs.empty() )
			{
				nStoredProcedureArguments::tGetShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), shipIDs );
				field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 5, &request );
				return;
			}
		}
	}
	fn_00588050();
}
