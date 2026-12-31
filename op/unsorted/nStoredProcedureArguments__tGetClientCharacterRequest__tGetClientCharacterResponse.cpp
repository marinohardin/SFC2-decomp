// Unit:      unsorted/nStoredProcedureArguments__tGetClientCharacterRequest__tGetClientCharacterResponse.cpp
// Functions: 0x00553c24 to 0x00553cfb, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

// HYPOTHESIS: writes the response's list to the stream, the output twin of fn_00554004.
nDataStore::tOutput& fn_00553fa5(nDataStore::tOutput& output, const tAddItem& item );

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00553c18
void fn_00553c18() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553c24
tGetClientCharacterRequest::tGetClientCharacterResponse::tGetClientCharacterResponse()
	: tResponse( 0 )
{
}

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00553c4d ??_GtGetClientCharacterResponse@tGetClientCharacterRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00553c69 ??1tGetClientCharacterResponse@tGetClientCharacterRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00553c9e
tGetClientCharacterRequest::tGetClientCharacterResponse::tGetClientCharacterResponse( const tAddItem& item )
	: tResponse( 0 ), field_10( item )
{
}

// FUNCTION: STARFLEETOP 0x00553cdc
void tGetClientCharacterRequest::tGetClientCharacterResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	fn_00553fa5( output, field_10 );
}

// FUNCTION: STARFLEETOP 0x00553cfb
void tGetClientCharacterRequest::tGetClientCharacterResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	fn_00554004( input, field_10 );
}

};
