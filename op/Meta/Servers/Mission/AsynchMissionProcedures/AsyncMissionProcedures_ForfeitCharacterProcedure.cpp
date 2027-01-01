// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_ForfeitCharacterProcedure.cpp
// Functions: 0x0057b195 to 0x0057b4ac, 2 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <vector>

#include "unsorted/nAsyncMissionProcedures__tForfeitCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/AccessPointer.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005419ed_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054d279_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tSpecEntry.h"

using nException::tBaseException;

// Defined in unsorted/fn_00404000.cpp, unsorted/fn_0053F000.cpp and unsorted/fn_0042D000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::vector< tServCharacter >::~vector();
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// The blank lines keep the assertion below on the original's line, 132.



































































// HYPOTHESIS: the callback for the character the relay sends back (the answer to the request of
// 0x0057b07e): keeps the character's name and, when the event names no hex, its position, makes
// the prefix of this procedure's log lines, changes the character and writes it back.
// HYPOTHESIS: fn_005430ad_owner is the placeholder class unsorted/fn_00543000.cpp gives the
// character record.
// MATCH-ONLY: the linker folded several getters this calls with others of the same code; the
// casts reach them under the names the symbol table has (0x006fd600, 0x00719490, 0x0058c2e1,
// 0x0055e877), and push_back as the claim of its body (0x0054d279) declares it.
// FUNCTION: STARFLEETOP 0x0057b195
void nAsyncMissionProcedures::tForfeitCharacter::fn_0057b195( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		nLog::error << "Tried to change a character to host, but the character object is not included in the message" << nLog::report;
		vfunction3();
		return;
	}

	std::vector< tServCharacter >& characters = *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
	tServCharacter* aCharacter = characters.begin();
	validate( aCharacter );

	std::stringstream stream;
	fn_00404e8a( stream << "FFC (" << (int32u)( (tBaseException&)aCharacter->GetID() ).tBaseException::GetFile() << ":", ( (fn_005430ad_owner*)aCharacter )->fn_00543459() ) << "): ";
	field_88 = stream.str();
	fn_00404e8a( nLog::info, field_88 ) << "Got character for update" << nLog::report;

	field_78 = ( (fn_005430ad_owner*)aCharacter )->fn_00543459();
	if( field_48.field_1c.fn_0055f269() == -1 && field_48.field_1c.fn_005e8f21() == -1 )
	{
		field_48.field_1c = ( (fn_005430ad_owner*)aCharacter )->fn_005434b1();
	}
	( (fn_005430ad_owner*)aCharacter )->fn_00543634();

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ) );
	fn_00719050();
	{
		nDatabase::tDatabaseObjectUpdate update( *characters.begin() );
		( (fn_0054d279_owner&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).fn_0054d279( (int)&update );
	}
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 10, &request );
}

















// The blank lines keep the two checks below on the original's lines, 195 and 199.

// HYPOTHESIS: the callback for the answer to the update 0x0057b195 sends: checks that the character
// written back is the one that forfeits, then asks the database for the ships of its ship caches.
// HYPOTHESIS: field_48.field_0c is the original's fForfeitEvent.fCharID and the second vector of
// the response what its GetCharacterVector returns; the texts of the two checks name them, so the
// checks are written out here instead of through validate.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490, 0x0058c2e1, 0x0055d2b3, 0x0055e877, 0x00604259).
// FUNCTION: STARFLEETOP 0x0057b4ac
void nAsyncMissionProcedures::tForfeitCharacter::fn_0057b4ac( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_88 ) << "Character updated" << nLog::report;
	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		nLog::error << "Tried to update a character to host, but the character object is not included in the message" << nLog::report;
		throw;
	}

	nDatabase::tID charID = ( *(std::vector< nDatabase::tID >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )[0];
	if( !( charID == field_48.field_0c ) ) { nException::tValidationFailed failed( "charID == fForfeitEvent.fCharID", __FILE__, __LINE__ ); failed.ReportException(); }

	std::vector< tServCharacter >::iterator pCharacter = ( (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3() ).begin();

	if( !( pCharacter != ( (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3() ).end() ) ) { nException::tValidationFailed failed( "pCharacter != response.GetCharacterVector().end()", __FILE__, __LINE__ ); failed.ReportException(); }

	if( pCharacter == ( (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3() ).end() )
	{
		vfunction3();
		return;
	}

	nStoredProcedureArguments::tGetShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ) );
	fn_0042c709_ptr shipCaches = ( (fn_005430ad_owner*)pCharacter )->fn_005434f7();
	for( std::vector< fn_005419e4_entry >::const_iterator it = ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).begin();
		it != ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).end(); ++it )
	{
		( (std::vector< nDatabase::tID >&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).push_back( ( (const fn_005419ed_owner*)it )->fn_005419ed() );
	}
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 6, &request );
}
