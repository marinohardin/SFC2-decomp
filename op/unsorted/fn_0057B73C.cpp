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
#include "unsorted/fn_0053cf1f_owner.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShip.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/tTeamMissionCompleteResults.h"

using nException::tBaseException;

// Defined in unsorted/fn_00404000.cpp, unsorted/fn_00483000.cpp (0x0048333e) and
// unsorted/fn_0045D000.cpp (0x0045d001).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::vector< tShip >::~vector();
template<> std::vector< tShip >& std::vector< tShip >::operator=( const std::vector< tShip >& _X );

extern "C" int atexit(void (*func)(void));

// MATCH-ONLY: never called; it makes this unit use std::string::npos before VC6 emits
// append( const char*, size_type ) (0x0040ed42), whose copy would otherwise fold the value.
void fn_0040ed42_npos( std::string* to, const std::string* from )
{
	*to = *from;
}
void fn_0040ed42_use( std::string* to )
{
	to->append( "", 1 );
}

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

// HYPOTHESIS: the callback for the answer to the update 0x0057b73c sends: makes the results of a
// mission with one team, the character that forfeits and its ships, sends them on as the answer
// to a ready to play request and tells the players.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x0055d2b3, 0x00598e8d) and the vector's push_back as the claim of its body (0x0053cf1f) declares
// it; tObject_005d27f1 is laid out as fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x0057b8de
void nAsyncMissionProcedures::tForfeitCharacter::fn_0057b8de( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateShipsRequest::tUpdateShipsResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_88 ) << "Updated ships" << nLog::report;
	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		nLog::error << "Tried to update ships, but the ship objects are not included in the message" << nLog::report;
		throw;
	}

	tMissionCompleteResults results;
	tTeamMissionCompleteResults team;
	results.m_0c = field_48.field_1c;
	team.field_0xc = 0;
	team.field_0x10 = field_48.field_0c;
	team.field_0x20 = (const std::vector< tShip >&)( (tSpecEntry&)response ).fn_0055d2b3();
	team.field_0x30 = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00586141();
	team.field_0x34 = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_0058615c();
	team.field_0x38 = 0;
	team.field_0x4c = -1;
	team.field_0x3c = "";
	team.field_0x50 = 0;
	( (fn_0053cf1f_owner*)&results.m_20 )->fn_0053cf1f( (int)&team );

	vfunction3();

	nStoredProcedureArguments::tReadyToPlayRequest::tResponse message( results, field_48.field_0c, field_78, true );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 2, &message );
	fn_005a616c_class().fn_005a616c( std::string( field_78 + " has forfeited a mission." ), 0, 3, 3, 0 );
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
