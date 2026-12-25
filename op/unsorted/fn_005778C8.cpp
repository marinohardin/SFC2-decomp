// Unit:      unsorted/fn_005778C8.cpp
// Functions: 0x005778c8 to 0x00577e43, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/GetPreparedMissionRequest.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00553928_owner.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_0053f491_elem.h"
#include "unsorted/fn_0057a4ab_Ostream.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMissionMatcherCtlrS.h"

using nException::tBaseException;

// Defined in unsorted/fn_00404000.cpp, unsorted/fn_0053F000.cpp and unsorted/fn_0042D000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// HYPOTHESIS: the callback for the start message: keeps the response it carries and the ID in
// it, makes the prefix of this procedure's log lines, and asks the database for the prepared
// missions of that ID, unless the response's first value (+0x10) is -2. Both branches return:
// with one exit the locals take other places in the frame.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: tID::GetObjectID is tBaseException::GetFile
// (0x006fd600), tAsyncProcedure::fn_00719490 is tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x005778c8
void nAsyncMissionProcedures::tChooseMission::fn_005778c8( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;
	field_1d4 = field_4c.field_14;

	std::stringstream stream;
	stream << "CM (" << (int32u)( (tBaseException&)field_1d4 ).tBaseException::GetFile() << "): ";
	field_1e4 = stream.str();

	if( field_4c.field_10 == -2 )
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "is ignoring mission (already in draft or just chose a mission)" << nLog::report;
		vfunction3();
		return;
	}
	else
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "Start: Getting matching PreparedMissions package" << nLog::report;
		fn_00719050();
		nStoredProcedureArguments::tGetPreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ), field_1d4, false );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x35, &request );
		return;
	}
}

// Defined in unsorted/fn_0053D691.cpp and unsorted/fn_0041A000.cpp.
template<> std::vector< nDatabase::tID >::~vector();
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( long _X );

// HYPOTHESIS: the callback for the database's prepared missions (the answer to the request
// above): keeps them, takes the mission the response's first value (+0x10) picks and asks for the
// characters near it, or reports that none was chosen.
// The casts name the callees by the classes they are claimed on: fn_0053f25c_owner is
// tPreparedMissions, its elements are mission profiles, and 0x0058c2e1 is a getter of the member
// at +0x10 that several responses share.
// FUNCTION: STARFLEETOP 0x00577ab3
void nAsyncMissionProcedures::tChooseMission::fn_00577ab3( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPreparedMissionRequest::tGetPreparedMissionResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f25c()->empty() )
	{
		if( (int32)field_4c.field_10 >= 0 )
		{
			fn_00404e8a( nLog::error, field_1e4 ) << "Missions no longer in database" << nLog::report;
		}
		else
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "No missions had been prepared (player moving)" << nLog::report;
		}
		fn_00579ed9( field_1d4 );
		vfunction3();
		return;
	}

	field_580.fn_0053edc7( *(const tPreparedMissions*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	field_44->fn_0058319a( (fn_0053f25c_owner&)field_580 );

	int32 choice = field_4c.field_10;
	if( choice >= (int32)( (fn_0053f25c_owner&)field_580 ).fn_0053f25c()->size() )
	{
		(std::ostream&)( (fn_0057a4ab_Ostream&)( fn_00404e8a( nLog::error, field_1e4 ) << "Has chosen mission #" << choice << " but maximum choice is " ) ).fn_0057a4ab( ( (fn_0053f25c_owner&)field_580 ).fn_0053f25c()->size() - 1 )
			<< " (corrected to #0)" << nLog::report;
		choice = 0;
	}

	if( choice == -1 || !field_4c.field_24 )
	{
		fn_0057a1c7( field_1d4, 0 );
		if( !field_4c.field_24 && choice >= 0 )
		{
			fn_00579ed9( field_1d4 );
			fn_0057a2d6( field_1d4 );
		}
		else
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "Has chosen no mission" << nLog::report;
		}
		vfunction3();
		return;
	}

	fn_00404e8a( nLog::info, field_1e4 ) << "Has chosen a mission" << nLog::report;
	field_340 = (const tMissionProfile&)( *( (fn_0053f25c_owner&)field_580 ).fn_0053f25c() )[ choice ];

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), false );
	( (fn_00553928_owner&)request ).fn_00553928( *(const fn_00553928_arg*)( (fn_0053f25c_owner&)field_580 ).fn_0053f268() );
	fn_00719050();
	fn_00404e8a( nLog::info, field_1e4 ) << "Asking for nearby humans to be refreshed" << nLog::report;
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
}
