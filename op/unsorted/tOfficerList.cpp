// The streaming slots and the third virtual of tOfficerList.
#include "unsorted/tShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x004526fc
void tOfficerList::StreamOut( nDataStore::tOutput& output ) const
{
	for ( unsigned int i = 7; i > 0; i-- )
		output << *(const tOfficer *)&field_0xc[(i - 1) * 0x28];
}

// FUNCTION: STARFLEETOP 0x00452720
void tOfficerList::StreamIn( nDataStore::tInput& input )
{
	for ( unsigned int i = 7; i > 0; i-- )
		input >> *(tOfficer *)&field_0xc[(i - 1) * 0x28];
}

// FUNCTION: STARFLEETOP 0x00452744
bool tOfficerList::vfunction4()
{
	int total = 0;
	for ( unsigned int i = 7; i > 0; i-- )
		total += ( (const tOfficer *)&field_0xc[(i - 1) * 0x28] )->field_0xc.size();
	return total ? true : false;
}
