#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00551d1b
void fn_00551d1b() { atexit( fn_004bd431 ); }

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00551d27
tCreateAICharactersRequest::tCreateAICharactersResponse::tCreateAICharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x00551d53 ??_GtCreateAICharactersResponse@tCreateAICharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551d6f ??1tCreateAICharactersResponse@tCreateAICharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00551da4
void tCreateAICharactersRequest::tCreateAICharactersResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	// MATCH-ONLY: the cast; the stream operator is declared over a stand-in element type (see the header).
	input >> (std::vector< fn_0054340c_owner >&)m_10;
}

// FUNCTION: STARFLEETOP 0x00552cab
void tCreateAICharactersRequest::tCreateAICharactersResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	// MATCH-ONLY: the cast; the stream operator is declared over a stand-in element type (see the header).
	output<< (const std::vector< fn_0054340c_owner >&)m_10;
}
