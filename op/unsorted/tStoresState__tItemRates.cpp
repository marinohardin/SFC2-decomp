// Unit:      unsorted/tStoresState__tItemRates.cpp
// Functions: 0x0045120b to 0x0045133a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tStoresState.h"

namespace nDataStore
{

// MATCH-ONLY: operator<<( double ) is declared inline in Common/DataStore, so the compiler emits
// its out-of-line copy (0x00451319) only for a use it cannot inline; this pointer is that use.
tOutput& (tOutput::*gEmitOutputDouble)( double ) = &tOutput::operator<<;

// FUNCTION: STARFLEETOP 0x00451319
tOutput& tOutput::operator<<( double value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

}

namespace nDataStore
{

// MATCH-ONLY: the original's copy of this vector read is at 0x004527ed, in another unit. Declaring
// it as a plain overload keeps this unit from instantiating the header's template.
tInput& operator>>( tInput& input, std::vector<tHexPoint>& value );

}

// FUNCTION: STARFLEETOP 0x0045133a
void tStoresState::tItemRates::vfunction3( nDataStore::tInput& input )
{
	for( int i = 0; i < 4; i++ )
		input >> m10[i];

	for( int j = 0; j < 3; j++ )
		input >> m30[j];

	input >> m48;
}
