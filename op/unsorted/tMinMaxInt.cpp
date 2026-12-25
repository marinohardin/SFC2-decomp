// Unit:      unsorted/tMinMaxInt.cpp
// Functions: 0x006715f0 to 0x006716a0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tMinMaxInt.h"

// FUNCTION: STARFLEETOP 0x006715f0
void tMinMaxInt::vfunction4( long param_1 )
{
	if ( m20 != param_1 )
	{
		m20 = param_1;
		if ( param_1 > m1c )
			vfunction3( param_1 );
		if ( m20 > m18 )
			vfunction2( m20 );
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x00671630
void tMinMaxInt::vfunction3( long param_1 )
{
	if ( m1c != param_1 )
	{
		m1c = param_1;
		if ( param_1 < m20 )
			vfunction4( param_1 );
		if ( m1c < m18 )
			vfunction2( m1c );
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x00671670
void tMinMaxInt::vfunction2( long param_1 )
{
	if ( param_1 > m1c )
		param_1 = m1c;
	if ( param_1 < m20 )
		param_1 = m20;
	if ( param_1 != m18 )
	{
		m18 = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x006716a0
void tMinMaxInt::fn_006716a0( long aMin, long aMax )
{
	if ( aMin <= aMax && ( m20 != aMin || m1c != aMax ) )
	{
		m1c = aMax;
		m20 = aMin;
		if ( m18 < aMin )
			vfunction2( aMin );
		if ( m18 > m1c )
			vfunction2( m1c );
		fn_006712c0( 3, 0 );
	}
}
