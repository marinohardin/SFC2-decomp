// Unit:      unsorted/tPoliticalTensionMatrix__tPoliticalTensionVector__tPoliticalTension.cpp
// Functions: 0x0053ada7 to 0x0053adc8, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPoliticalTensionMatrix.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0053ada7
tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension::tPoliticalTension()
	: field_0xc( -1 ), field_0x10( 0 ), field_0x14( 0.0f )
{
}

// FUNCTION: STARFLEETOP 0x0053adc8
void tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0xc << field_0x10 << field_0x14;
}
