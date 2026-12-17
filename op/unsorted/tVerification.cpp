// Unit: unsorted/tVerification.cpp
//
// Functions of tVerification (RTTI); the original file is not known.

#include "unsorted/tVerification.h"

// HYPOTHESIS: the original may have left this copy constructor to the compiler; it copies the
// base, the map and the CRC table member by member.
// FUNCTION: STARFLEETOP 0x0055fae0
tVerification::tVerification( const tVerification& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_20( other.field_20 )
{
}

// MATCH-ONLY: the class's own destructor (0x005d098d); its body is empty, the map at +0x0c and
// the tCRC32 at +0x20 are destroyed implicitly, and it compiles to the original's 74 bytes.
// FUNCTION: STARFLEETOP 0x0055fb62
tVerification::~tVerification()
{
}

// FUNCTION: STARFLEETOP 0x005d0933
tVerification::tVerification()
{
}

// FUNCTION: STARFLEETOP 0x005d09d7
void tVerification::StreamOut( nDataStore::tOutput& output ) const
{
	fn_005d1101( output, field_0c );
}

// FUNCTION: STARFLEETOP 0x005d09e9
void tVerification::StreamIn( nDataStore::tInput& input )
{
	fn_005d115f( input, field_0c );
}
