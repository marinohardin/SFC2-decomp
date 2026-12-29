// Unit:      unsorted/nAsyncShipProcedures__tCreateShips_00587464.cpp
// Functions: 0x00587464 to 0x005877c4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncShipProcedures__tCreateShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0058d7fa_owner.h"
#include "unsorted/fn_005eae6a_owner.h"
#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tMetaSpecLoader.h"
#include "unsorted/tShip.h"

// Defined in unsorted/fn_00427382.cpp, unsorted/fn_00483000.cpp and unsorted/fn_0053D691.cpp.
template<> std::vector< tShip >::vector( const std::vector< tShip >& _X );
template<> std::vector< tShip >::~vector();
template<> std::vector< nDatabase::tID >::~vector();

// Defined in unsorted/fn_005C7EAC.cpp.
long __fastcall fn_005c7fb3( char* param_1 );

// HYPOTHESIS: the record the last function below adjusts; only its two numbers are known.
struct fn_005877c4_record
{
	char	pad00[0x14];
	int		m_14;
	int		m_18;
};

bool __stdcall fn_005877c4( int param_1, fn_005877c4_record* record );

// HYPOTHESIS: the callback for the request: makes a ship from each of the request's parameter sets and
// sends them to the database to be stored; when none could be made, answers the request with 1.
// HYPOTHESIS: the relay takes the vector of ships where its claim (0x0058e19a) says tShip&.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x005eae6a,
// 0x005c7fb3, 0x0055e613, 0x00719490). 0x005877c4 ignores the object the original loads into ecx for
// it, and is claimed as a plain function.
// FUNCTION: STARFLEETOP 0x00587464
void nAsyncShipProcedures::tCreateShips::fn_00587464( const nDataStore::tBuffer* buffer )
{
	union { bool ( __stdcall *plain )( int, fn_005877c4_record* ); bool ( tCreateShips::*member )( int, fn_005877c4_record* ); } check;
	check.plain = ::fn_005877c4;

	nDataStore::tInput input( buffer );
	input >> field_4c;

	fn_00719050();

	bool created = false;
	std::vector< tShip > ships;
	for( fn_005578b0_Element* it = ( (fn_005578b0_Vector*)( (fn_005eae6a_owner&)field_4c ).fn_005eae6a() )->m04;
		it != ( (fn_005578b0_Vector*)( (fn_005eae6a_owner&)field_4c ).fn_005eae6a() )->m08; ++it )
	{
		tMetaSpecLoader::tCreateShipParams params( (int)it );
		if( ( this->*check.member )( fn_005c7fb3( (char*)&field_4c ), (fn_005877c4_record*)&params )
			&& ( (fn_0058d7fa_owner*)fShipRelayS )->fn_0058e19a( fn_005c7fb3( (char*)&field_4c ), (tShip&)ships, tMetaSpecLoader::tCreateShipParams( (int)&params ) ) )
		{
			created = true;
		}
	}

	if( created )
	{
		nStoredProcedureArguments::tStoreShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), ships, ( (const nStoredProcedureArguments::tSellShipRequest&)field_4c ).fn_0055e613() );
		field_1c->fn_00714020( field_48.Get(), 8, &request );
	}
	else
	{
		fn_00719050();
		std::vector< nDatabase::tID > ids;
		nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsResponse response( &field_4c, ids );
		response.fn_00716310( 1 );
		nSwitch::tRequestWithResponse* request = &field_4c;
		field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
	}
}

// HYPOTHESIS: the callback for the database's answer: answers the request with the IDs of the ships
// stored.
// MATCH-ONLY: the casts reach the folded getter 0x0058c2e1 under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x00587690
void nAsyncShipProcedures::tCreateShips::fn_00587690( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tStoreShipsRequest::tStoreShipsResponse stored;
	input >> stored;

	fn_00719050();

	std::vector< nDatabase::tID > ids;
	for( std::vector< tShip >::iterator it = ( (std::vector< tShip >&)( (tMetaClientMapQueue&)stored ).fn_0058c2e1() ).begin();
		it != ( (std::vector< tShip >&)( (tMetaClientMapQueue&)stored ).fn_0058c2e1() ).end(); ++it )
	{
		ids.push_back( it->GetID() );
	}

	nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsResponse response( &field_4c, ids );
	response.fn_00716310( 0 );
	nSwitch::tRequestWithResponse* request = &field_4c;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}

// HYPOTHESIS: a free function: it reads no this, and nothing names its caller.
// FUNCTION: STARFLEETOP 0x005877c4
bool __stdcall fn_005877c4( int param_1, fn_005877c4_record* record )
{
	if( param_1 >= 8 && param_1 <= 15 )
	{
		if( record->m_14 == record->m_18 )
		{
			if( record->m_14 >= 13 && record->m_14 <= 16 )
				return false;
		}
		else if( record->m_14 >= 13 && record->m_14 <= 16 && record->m_18 >= 13 && record->m_18 <= 16 )
			return false;
		else if( record->m_14 >= 13 && record->m_14 <= 16 )
			record->m_14 = 17;
		else if( record->m_18 >= 13 && record->m_18 <= 16 )
			record->m_18 = 12;
	}
	return true;
}
