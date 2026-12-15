#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tShip.h"

// FUNCTION: STARFLEETOP 0x0045266c
void tOfficer::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0xc << field_0x1c << field_0x20 << field_0x24;
}
