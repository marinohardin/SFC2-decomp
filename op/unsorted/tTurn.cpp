#include "unsorted/tTurn.h"

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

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
