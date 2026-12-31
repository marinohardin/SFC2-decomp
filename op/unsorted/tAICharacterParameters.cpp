#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
// Unit:      unsorted/tAICharacterParameters.cpp
// Functions: 0x005988f7 to 0x00598a73, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "unsorted/tAICharacterParameters.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005988eb _$E19
fn_004bd431_Object g_005988eb_object;

// FUNCTION: STARFLEETOP 0x005988f7
tAICharacterParameters::tAICharacterParameters()
	: tStreamable( false ), field_0xc( 0 ), field_0x10( 0, 0 ), field_0x24( -1 ), field_0x28( 0 ), field_0x50( 0 ), field_0x54( 0 ), field_0x58( false ), field_0x59( false )
{
}

// FUNCTION: STARFLEETOP 0x00598956
tAICharacterParameters::tAICharacterParameters( long a0c, tHexPoint a10, long a24, long a28, tStrength a2c, long a50, long a54, bool a58, bool a59 )
	: tStreamable( false ), field_0xc( a0c ), field_0x10( a10 ), field_0x24( a24 ), field_0x28( a28 ), field_0x2c( a2c ), field_0x50( a50 ), field_0x54( a54 ), field_0x58( a58 ), field_0x59( a59 )
{
}

// FUNCTION: STARFLEETOP 0x005989ee
void tAICharacterParameters::StreamOut( nDataStore::tOutput& output ) const
{
	output << (unsigned long)field_0xc << field_0x10 << (unsigned long)field_0x24 << (unsigned long)field_0x28 << field_0x2c << (unsigned long)field_0x50 << (unsigned long)field_0x54 << field_0x58 << field_0x59;
}

// FUNCTION: STARFLEETOP 0x00598a73
void tAICharacterParameters::StreamIn( nDataStore::tInput& input )
{
	input >> field_0xc >> field_0x10 >> field_0x24 >> field_0x28 >> field_0x2c >> field_0x50 >> field_0x54 >> field_0x58 >> field_0x59;
}
