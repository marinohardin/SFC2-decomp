// Unit:      unsorted/tStoresState__tItemRates.cpp
// Functions: 0x0045120b to 0x0045133a, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tStoresState.h"
#include "unsorted/tStoresState__tFighterInfo.h"
// FUNCTION: STARFLEETOP 0x0045120b
tStoresState::tItemRates::tItemRates()
{
	// The source and destination overlap, so the first rate is carried into all four.
	// MATCH-ONLY: a block copy of three doubles; the original copies the six words in line, which
	// /O1 does for a structure assignment and not for a memcpy call.
	struct tThreeRates { double value[3]; };
	double* rate = m10;
	*rate = 1.0;
	*(tThreeRates*) (rate + 1) = *(tThreeRates*) rate;

	for( int i = 0; i < 3; i++ )
	{
		switch( i )
		{
		case 0:
			m30[0] = 2.0;
			break;
		case 1:
			m30[1] = 4.0;
			break;
		case 2:
			m30[2] = 4.0;
			break;
		}
	}
}

namespace nDataStore
{

// MATCH-ONLY: a plain overload, so this unit calls the original's vector write (0x005500fa) instead
// of instantiating the header's template.
// HYPOTHESIS: 0x005500fa writes the vector<tStoresState::tFighterInfo>.
tOutput& operator<<( tOutput& output, const std::vector<tStoresState::tFighterInfo>& value );

}

// FUNCTION: STARFLEETOP 0x00451276 ??_GtItemRates@tStoresState@@UAEPAXI@Z

// The implicit destructor, as the deleting destructor above calls it.
// FUNCTION: STARFLEETOP 0x00451292 ??1tItemRates@tStoresState@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004512c7
void tStoresState::tItemRates::StreamOut( nDataStore::tOutput& output ) const
{
	for( int i = 0; i < 4; i++ )
		output << m10[i];

	for( int j = 0; j < 3; j++ )
		output << m30[j];

	output << m48;
}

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
tInput& operator>>( tInput& input, std::vector<tStoresState::tFighterInfo>& value );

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
