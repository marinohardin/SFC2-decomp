// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.cpp
// Functions: 0x00553046 to 0x0055317a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055303a
void fn_0055303a() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00553046
nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse::tGetCharacterPositionResponse()
	: tResponse( 0 ), field_10( false )
{
}

// The destructors are implicit; the constructor above makes this unit emit them with the vtable.
// FUNCTION: STARFLEETOP 0x00553090 ??_GtGetCharacterPositionResponse@tGetCharacterPositionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005530ac ??1tGetCharacterPositionResponse@tGetCharacterPositionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005530f3
nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse::tGetCharacterPositionResponse( const tMetaMapHex& hex, const tHexPoint& point )
	: tResponse( 0 ), field_10( hex ), field_e0( point )
{
}

// FUNCTION: STARFLEETOP 0x00553143
void nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares this body with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << field_10 << field_e0;
}

// FUNCTION: STARFLEETOP 0x0055317a
void nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> field_10 >> field_e0;
}
