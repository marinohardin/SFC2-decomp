// Unit:      unsorted/fn_005B6A41.cpp
// Functions: 0x005b6a41 to 0x005b6b81, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCompressedPosition.h"
#include "Common/DataStore/DataStoreInput.h"

// HYPOTHESIS: the two coordinates are read as longs.
// FUNCTION: STARFLEETOP 0x005b6a41
void tCompressedPosition::fn_005b6a41( nDataStore::tInput& input )
{
	input >> reinterpret_cast<long&>( m_0c ) >> reinterpret_cast<long&>( m_10 );
}

// The original tests m_0c against both limits.
// FUNCTION: STARFLEETOP 0x005b6a5c
bool tHexPoint::fn_005b6a5c( int a, int b )
{
	if( m_0c < 0 || m_10 < 0 || ( a > 0 && b > 0 && ( m_0c >= a || m_0c >= b ) ) )
	{
		return false;
	}
	return true;
}
