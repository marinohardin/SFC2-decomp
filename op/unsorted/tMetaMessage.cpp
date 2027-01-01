#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)

//	unsorted/tMetaMessage.cpp
//
//	tMetaMessage's stream functions.

#include "unsorted/tMetaMessage.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cf36d
void fn_005cf36d()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cf379
tMetaMessage::tMetaMessage()
	: field_2c( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005cf3ca
tMetaMessage::tMetaMessage( const std::string& text, const nDatabase::tID& id, int32 value, int32 )
	: field_0c( text ), field_1c( id ), field_2c( value )
{
}

// FUNCTION: STARFLEETOP 0x005cf44d
void tMetaMessage::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c << (int32u)field_2c;
}

// FUNCTION: STARFLEETOP 0x005cf473
void tMetaMessage::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c >> field_2c;
}
