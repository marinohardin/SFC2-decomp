// Unit:      unsorted/fn_0057B73C.cpp
// Functions: 0x0057b73c to 0x0057bba8, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "unsorted/nAsyncMissionProcedures__tForfeitCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546286.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tShip.h"

using nException::tBaseException;

// Defined in unsorted/fn_00404000.cpp and unsorted/fn_00483000.cpp (0x0048333e).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::vector< tShip >::~vector();

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the callback for the ships 0x0057b4ac asks for: when the flag is set, picks the ship
// with the highest value of 0x00410223 and calls 0x00546286 on it, then writes the ships back.
// HYPOTHESIS: 0x0055c896 gets the ships themselves here; the updates its declaration names come
// from the claim of 0x0055c7b8, which passes its argument on.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490, 0x0058c2e1).
// FUNCTION: STARFLEETOP 0x0057b73c
void nAsyncMissionProcedures::tForfeitCharacter::fn_0057b73c( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_88 ) << "Got ships for update" << nLog::report;
	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		nLog::error << "Tried to get ships for update, but the ship objects are not included in the message" << nLog::report;
		throw;
	}

	std::vector< tShip >& ships = *(std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
	if( field_98 )
	{
		std::vector< tShip >::iterator best = ships.begin();
		int highest = 0;
		for( std::vector< tShip >::iterator it = ships.begin(); it != ships.end(); ++it )
		{
			if( it->fn_00410223() > highest )
			{
				highest = it->fn_00410223();
				best = it;
			}
		}
		( (c_00546286*)best )->fn_00546286();
	}

	fn_00719050();
	nStoredProcedureArguments::tUpdateShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ) );
	request.fn_0055c896( (const std::vector< nDatabase::tDatabaseObjectUpdate >&)ships );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 7, &request );
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0057bb90
void fn_0057bb90()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0057bb9c
void fn_0057bb9c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0057bba8
void fn_0057bba8()
{
	atexit(fn_004bd431);
}
