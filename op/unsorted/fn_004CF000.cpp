// Unit:      unsorted/fn_004CF000.cpp
// Functions: 0x004cf315 to 0x004cf610, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShadowBase.h"

// FUNCTION: STARFLEETOP 0x004cf315
void tValueIntStat::fn_004cf315( long param_1 )
{
	if ( param_1 != m18.m08 )
	{
		m18.m08 = param_1;
		fn_006712c0( 3, 0 );
	}
}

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

// FUNCTION: STARFLEETOP 0x004cf379
tWeaponStat::tWeaponStat() throw()
{
	m00 = -1;
	m04 = 0xd;
	m08 = 0;
	m09 = false;
	m0c = 0;
	m24 = 1.0f;
	m28 = 1;
	m2c = 1.0f;
	m30 = 0;
	m34 = 0;
	for ( int i = 0; i < 10; i++ )
	{
		m38[i] = 0;
		if ( i < 5 )
			m10[i] = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x004cf3c4 ??0tValueWeaponStat@@QAE@XZ

// MATCH-ONLY: never called; an array of the class makes the compiler emit its implicit
// constructor (0x004cf3c4) out of line.
tValueWeaponStat *fn_004cf3c4_emit()
{
	return new tValueWeaponStat[2];
}

// FUNCTION: STARFLEETOP 0x004cf3fa
void tValueWeaponStat::fn_004cf3fa( char param_1 )
{
	if ( param_1 != m18.m08 )
	{
		m18.m08 = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf412
void tValueWeaponStat::fn_004cf412( char param_1 )
{
	if ( param_1 != *(char *)&m18.m09 )
	{
		*(char *)&m18.m09 = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf42a
void tValueWeaponStat::fn_004cf42a( long param_1 )
{
	if ( param_1 != m18.m0c )
	{
		m18.m0c = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf442
void tValueWeaponStat::fn_004cf442( long param_1, float param_2 )
{
	if ( param_2 != m18.m10[param_1] )
	{
		float old = m18.m10[param_1];
		m18.m10[param_1] = param_2;
		if ( old + 1e-05f <= m18.m10[param_1] || old - 1e-05f >= m18.m10[param_1] )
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

// FUNCTION: STARFLEETOP 0x004cf4e0
void tValueWeaponStat::fn_004cf4e0( long param_1 )
{
	if ( param_1 != m18.m28 )
	{
		m18.m28 = param_1;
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

// FUNCTION: STARFLEETOP 0x004cf544
void tValueWeaponStat::fn_004cf544( long param_1 )
{
	if ( param_1 != m18.m30 )
	{
		m18.m30 = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf55c
void tValueWeaponStat::fn_004cf55c( long param_1 )
{
	if ( param_1 != m18.m34 )
	{
		m18.m34 = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf574
void tValueWeaponStat::fn_004cf574( long param_1, long param_2 )
{
	if ( param_2 != m18.m38[param_1] )
	{
		m18.m38[param_1] = param_2;
		fn_006712c0( 3, 0 );
	}
}

// HYPOTHESIS: the weapon and capture stats use this address and 0x004cf5ac for the same two
// setters, and the drop lists this one; which class's copy the original kept is not known.
// FUNCTION: STARFLEETOP 0x004cf594
void tValueIntStat::fn_004cf594( long param_1 )
{
	if ( param_1 != m18.m00 )
	{
		m18.m00 = param_1;
		fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf5ac
void tValueIntStat::fn_004cf5ac( long param_1 )
{
	if ( param_1 != m18.m04 )
	{
		m18.m04 = param_1;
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

// FUNCTION: STARFLEETOP 0x004cf610
void tValueWeaponStat::vfunction2( tWeaponStat param_1 )
{
	m18 = param_1;
	fn_006712c0( 3, 0 );
}
