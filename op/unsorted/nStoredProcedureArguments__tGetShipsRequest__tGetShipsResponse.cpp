// Unit:      unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.cpp
// Functions: 0x005589c1 to 0x00558a5d, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

// HYPOTHESIS: 0x0053e8db is declared on the input stream, as tSupplyDockInfo declares it.
nDataStore::tInput& fn_0053e8db( nDataStore::tInput& input, void* value );

namespace nDataStore
{
// HYPOTHESIS: the symbol table's name for 0x0053e950.
tInput& operator>>( tInput& input, std::vector<tShip>& value );
}

#include <stdlib.h>
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x005589b5
void fn_005589b5() { atexit( fn_004bd431 ); }

// MATCH-ONLY: the cast; the original hands the argument's word to tResponse's constructor.
// FUNCTION: STARFLEETOP 0x005589c1
nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse::tGetShipsResponse( const tGetShipsRequest* pRequest )
	: tResponse( (int32)pRequest )
{
}

// FUNCTION: STARFLEETOP 0x005589ed ??_GtGetShipsResponse@tGetShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, which the constructor above makes the compiler emit: a claim by symbol, with no body.
// FUNCTION: STARFLEETOP 0x00558a09 ??1tGetShipsResponse@tGetShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00558a3e
void nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	fn_0053e8db( (nDataStore::tInput&)output, (void*)&field_10 );
}

// FUNCTION: STARFLEETOP 0x00558a5d
void nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	nDataStore::operator>>( input, field_10 );
}
