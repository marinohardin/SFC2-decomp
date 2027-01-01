#include "unsorted/tTurn.h"

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

#include "unsorted/fn_00402fe2_sstream.h"

// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_00541618_tidy_use( std::string* text )
{
	text->~basic_string();
}

// FUNCTION: STARFLEETOP 0x00541618
tTurn::tTurn()
{
	fField48 = -1;
}

// FUNCTION: STARFLEETOP 0x00541637
void tTurn::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	output << (int32u)fField48;
}

// FUNCTION: STARFLEETOP 0x00541653
void tTurn::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	input >> (int32s&)fField48;
}

// FUNCTION: STARFLEETOP 0x00541670
void tTurn::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	tDatabaseObject::SQLFillInsertStream( SQL );

	*SQL << fField48 << " )";
}

// FUNCTION: STARFLEETOP 0x0054169d
void tTurn::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	*SQL << "Turn=" << fField48;
}

// FUNCTION: STARFLEETOP 0x005416d6
const char* tTurn::SQLTableName() const
{
	return "TurnDescription";
}

// FUNCTION: STARFLEETOP 0x005416dc
const char* tTurn::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, Turn ) ";
}
