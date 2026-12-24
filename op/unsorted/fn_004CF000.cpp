// Unit:      unsorted/fn_004CF000.cpp
// Functions: 0x004cf315 to 0x004cf610, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShadowBase.h"

// FUNCTION: STARFLEETOP 0x004cf32d
void tValueIntStat::fn_004cf32d( float param_1 )
{
	if ( param_1 != m18.m0c )
	{
		float old = m18.m0c;
		m18.m0c = param_1;
		if ( old + 1e-05f <= m18.m0c || old - 1e-05f >= m18.m0c )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf494
void tValueWeaponStat::fn_004cf494( float param_1 )
{
	if ( param_1 != m18.m24 )
	{
		float old = m18.m24;
		m18.m24 = param_1;
		if ( old + 1e-05f <= m18.m24 || old - 1e-05f >= m18.m24 )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf4f8
void tValueWeaponStat::fn_004cf4f8( float param_1 )
{
	if ( param_1 != m18.m2c )
	{
		float old = m18.m2c;
		m18.m2c = param_1;
		if ( old + 1e-05f <= m18.m2c || old - 1e-05f >= m18.m2c )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf5c4
void tValueCaptureStat::fn_004cf5c4( float param_1 )
{
	if ( param_1 != m18.m08 )
	{
		float old = m18.m08;
		m18.m08 = param_1;
		if ( old + 1e-05f <= m18.m08 || old - 1e-05f >= m18.m08 )
			fn_006712c0( 3, 0 );
	}
}
