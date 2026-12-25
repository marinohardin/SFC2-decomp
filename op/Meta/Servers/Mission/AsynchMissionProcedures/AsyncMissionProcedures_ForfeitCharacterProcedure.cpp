// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_ForfeitCharacterProcedure.cpp
// Functions: 0x0057b195 to 0x0057b4ac, 2 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>
#include <vector>

#include "unsorted/nAsyncMissionProcedures__tForfeitCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054d279_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/tAddressMgr.h"

using nException::tBaseException;

// Defined in unsorted/fn_00404000.cpp, unsorted/fn_0053F000.cpp and unsorted/fn_0042D000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::vector< tServCharacter >::~vector();
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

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
