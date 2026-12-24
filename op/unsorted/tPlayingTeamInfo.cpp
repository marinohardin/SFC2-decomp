// Unit:      unsorted/tPlayingTeamInfo.cpp
// Functions: 0x0053e5d4 to 0x0053e690, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)

#include "unsorted/tPlayingTeamInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// Defined in unsorted/fn_0053E8DB.cpp.
nDataStore::tInput& fn_0053e8db( nDataStore::tInput& input, void* object );

// FUNCTION: STARFLEETOP 0x0053e5d4
tPlayingTeamInfo::tPlayingTeamInfo()
	: field_0x50( 0 )
{
	fObjectVersion = 2;
}

// FUNCTION: STARFLEETOP 0x0053e638
inline tPlayingTeamInfo::~tPlayingTeamInfo()
{
}

// FUNCTION: STARFLEETOP 0x0053e690
void tPlayingTeamInfo::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: 0x0053e8db is declared on the input stream, as other units declare it.
	*(nDataStore::tOutput*)&fn_0053e8db( *(nDataStore::tInput*)&( output << field_0xc << field_0x1c << field_0x20 << field_0x24 << field_0x28 << field_0x2c << field_0x4c ), (void*)&field_0x3c ) << field_0x50 << field_0x54;
}
