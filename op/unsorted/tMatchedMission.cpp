// tMatchedMission (RTTI .?AVtMatchedMission@@; original file unknown).

// The exe calls the out-of-line copy of operator<<( const std::string& ) (0x0042a116).
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)

#include "unsorted/tMatchedMission.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

#include <stdlib.h>
#include <vector>

// HYPOTHESIS: the element class of the vector at +0x9c, as 0x0053cab7 is declared so far; the
// copy constructor (0x00427160) points to tPlayingTeamInfo.
#include "unsorted/fn_0053cab7_elem.h"

namespace nDataStore
{

// 0x0053cab7
template<>
tOutput& operator<<( tOutput& output, const std::vector< fn_0053cab7_elem >& value );

// 0x0053cb10
// MATCH-ONLY: declared, not instantiated from DataStoreInput.h's template: tPlayingTeamInfo.h
// declares no default constructor yet.
template<>
tInput& operator>>( tInput& input, std::vector< tPlayingTeamInfo >& value );

}

// The destructor wrapper registered below, claimed in tListBox_News.cpp.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0053c60b
void fn_0053c60b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0053c617
tMatchedMission::tMatchedMission()
	: tStreamable( 0 ), field_1c( "" ), field_2c( 0 ), field_60( -1, -1 ), field_74( "space00.mod" ),
	  field_ac( -2 ), field_b0( -2 ), field_f4( 0 ), field_f8( 0 ),
	  field_fc( "" ), field_10c( "" ), field_11c( "" ), field_12c( 5 ), field_130( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00427382
// FUNCTION: STARFLEETOP 0x0053c7ae
tMatchedMission::~tMatchedMission()
{
}

// FUNCTION: STARFLEETOP 0x0053c8b4
void tMatchedMission::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c << field_2c
		   << field_30 << field_60 << field_74
		   << field_fc << field_10c << field_11c
		   << field_12c << field_ac << field_b0
		   << field_b4 << field_d4
		   << *reinterpret_cast< const std::vector< fn_0053cab7_elem >* >( &field_9c )
		   << field_f8 << field_f4 << field_130
		   << field_84;
}

// FUNCTION: STARFLEETOP 0x0053c9b2
void tMatchedMission::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: the casts; the original calls the signed reader (0x00535998) for these words.
	input >> field_0c >> field_1c >> (int32s&)field_2c
		  >> field_30 >> field_60 >> field_74
		  >> field_fc >> field_10c >> field_11c
		  >> (int32s&)field_12c >> (int32s&)field_ac >> (int32s&)field_b0
		  >> field_b4 >> field_d4
		  >> field_9c
		  >> (int32s&)field_f8 >> (int32s&)field_f4 >> (int32s&)field_130
		  >> field_84;
}
