// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_RepairShips.cpp
// Functions: 0x005885dd to 0x00588869, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tRepairShips.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00544725_elem.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/tAddressMgr.h"

using nException::tBaseException;

// Defined in unsorted/fn_0053D691.cpp and unsorted/fn_00544000.cpp.
template<> std::vector< nDatabase::tID >::~vector();
template<> std::vector< fn_00544725_elem >::iterator std::vector< fn_00544725_elem >::erase( iterator _P );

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
// FUNCTION: STARFLEETOP 0x005885d1 _$E30
fn_004bd431_Object g_005885d1_object;
using namespace nAsyncShipProcedures;

// FUNCTION: STARFLEETOP 0x005885dd
nAsyncShipProcedures::tRepairShips::tRepairShips( void* relay ) : field_44( relay ), field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
#line 38
	validate( relay );
	fn_00718f10( 6, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588772 ) );
	fn_00718f10( 7, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588869 ) );
	fn_00718f10( 8, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588a3a ) );
	fn_00718f10( 9, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588be3 ) );
	fn_00719050();
}
#line 55

// MATCH-ONLY: the body is empty on purpose; the bytes are the compiler's own member and base
// destruction, as in 0x00589a43.
// FUNCTION: STARFLEETOP 0x00588705
// FUNCTION: STARFLEETOP 0x00588721
nAsyncShipProcedures::tRepairShips::~tRepairShips()
{
}

// HYPOTHESIS: the callback for the request: asks the character relay for the character it names.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x0055e877,
// 0x00719490). The lines above the validate of 0x00588869 keep it on the original's line 104.
// FUNCTION: STARFLEETOP 0x00588772
void nAsyncShipProcedures::tRepairShips::fn_00588772( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;

	fn_00719050();

	if( ( (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877() ).IsValid() )
	{
		nStoredProcedureArguments::tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877(), false );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 8, &request );
	}
	else
	{
		fn_00588c8f();
	}
}

// HYPOTHESIS: the callback for the character: drops from the request the ships that are not in
// its ship caches, then asks the database for the rest.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has
// (0x006fd600, 0x00719490, 0x00544725); fn_0042a480_object stands for tClientCharacter.
// FUNCTION: STARFLEETOP 0x00588869
void nAsyncShipProcedures::tRepairShips::fn_00588869( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	if( !( (tBaseException&)response ).tBaseException::GetFile() )
	{
		tClientCharacter* character = response.fn_00553d1a();
		std::vector< nDatabase::tID >& requestIDs = (std::vector< nDatabase::tID >&)field_4c.fn_005596e9();
		std::vector< nDatabase::tID > shipIDs;
		validate( character )
		else
		{
			( (fn_0042a480_object*)character )->FUN_0042ab25( shipIDs );
			if( !shipIDs.empty() )
			{
				std::vector< nDatabase::tID >::iterator id = requestIDs.begin();
				while( id != requestIDs.end() )
				{
					std::vector< nDatabase::tID >::iterator ship = shipIDs.begin();
					for( ;; )
					{
						if( ship != shipIDs.end() )
						{
							if( *ship == *id )
							{
								( (std::vector< fn_00544725_elem >&)shipIDs ).erase( (fn_00544725_elem*)ship );
								++id;
								break;
							}
							++ship;
						}
						else
						{
							id = (nDatabase::tID*)( (std::vector< fn_00544725_elem >&)requestIDs ).erase( (fn_00544725_elem*)id );
							break;
						}
					}
				}

				nStoredProcedureArguments::tGetShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ), requestIDs );
				field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 5, &request );
				return;
			}
		}
	}
	fn_00588c8f();
}
