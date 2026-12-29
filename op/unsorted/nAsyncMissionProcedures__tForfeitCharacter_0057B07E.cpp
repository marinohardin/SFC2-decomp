// Unit:      unsorted/nAsyncMissionProcedures__tForfeitCharacter_0057B07E.cpp
// Functions: 0x0057b07e to 0x0057b07e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncMissionProcedures__tForfeitCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_0057b07e_tidy_use( std::string* text )
{
	text->~basic_string();
}

using nException::tBaseException;

// Defined in unsorted/fn_0053F000.cpp and unsorted/fn_0053D691.cpp.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::vector< nDatabase::tID >::~vector();

// HYPOTHESIS: the callback for the forfeit event: keeps the event and asks the character relay for
// the character it names.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: tID::GetObjectID is tBaseException::GetFile
// (0x006fd600), tAsyncProcedure::fn_00719490 is tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x0057b07e
void nAsyncMissionProcedures::tForfeitCharacter::fn_0057b07e( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	nLog::info << "FFC (" << (int32u)( (tBaseException&)field_48.field_0c ).tBaseException::GetFile() << ") Forfeiting..." << nLog::report;

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), false );
	( (std::vector< nDatabase::tID >&)request.fn_0055e877() ).push_back( field_48.field_0c );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}
