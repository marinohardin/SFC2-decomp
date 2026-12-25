#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tShip.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/fn_00452794_erase.h"

// Empties the hold items (tStoresState's destructor calls it).
// MATCH-ONLY: the original's erase is the one claimed for vector<tHexPoint> (0x00452794), whose
// elements have the hold item's size; the cast calls it by that name.
// FUNCTION: STARFLEETOP 0x004525bb
void tStoresState::fn_004525bb()
{
	if( mfc.size() != 0 )
		((std::vector<tHexPoint>*)&mfc)->clear();
}

// FUNCTION: STARFLEETOP 0x004525e8
tOfficer::tOfficer() : field_0x1c( 1 ), field_0x20( 0 ), field_0x24( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00452637
tOfficer& tOfficer::operator=( const tOfficer& source )
{
	field_0xc = source.field_0xc;
	field_0x1c = source.field_0x1c;
	field_0x20 = source.field_0x20;
	field_0x24 = source.field_0x24;
	return *this;
}

// FUNCTION: STARFLEETOP 0x0045266c
void tOfficer::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0xc << field_0x1c << field_0x20 << field_0x24;
}

// FUNCTION: STARFLEETOP 0x0045269a
void tOfficer::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: the casts; the original calls the signed reader (0x00535998), which may be
	// the folded body of the unsigned one.
	input >> field_0xc >> (int32s&)field_0x1c >> (int32s&)field_0x20 >> (int32s&)field_0x24;
}

// FUNCTION: STARFLEETOP 0x004526cb
tOfficerList& tOfficerList::operator=( const tOfficerList& source )
{
	for ( int i = 7; i-- > 0; )
		*(tOfficer *)&field_0xc[i * 0x28] = *(const tOfficer *)&source.field_0xc[i * 0x28];
	return *this;
}
