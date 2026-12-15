#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// FUNCTION: STARFLEETOP 0x0054121a
tTeamMissionCompleteResults::tTeamMissionCompleteResults()
	: field_0xc( -1 ),
	  field_0x30( 0 ),
	  field_0x34( 0 ),
	  field_0x38( 0 ),
	  field_0x4c( 0 ),
	  field_0x50( 0 ),
	  field_0x54( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0053d342
// FUNCTION: STARFLEETOP 0x0054128d
tTeamMissionCompleteResults::~tTeamMissionCompleteResults()
{
}

// FUNCTION: STARFLEETOP 0x005412e5
void tTeamMissionCompleteResults::StreamOut( nDataStore::tOutput& output ) const
{
	*(nDataStore::tOutput*)&fn_0053e8db( *(nDataStore::tInput*)&( output << field_0xc << field_0x10 ), (void*)&field_0x20 ) << field_0x30 << field_0x34 << field_0x38 << field_0x3c << field_0x4c << field_0x50 << field_0x54;
}
