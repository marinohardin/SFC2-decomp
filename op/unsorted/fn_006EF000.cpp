// Unit:      unsorted/fn_006EF000.cpp
// Functions: 0x006ef120 to 0x006efff0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#include "unsorted/fn_006eed00_Object.h"

extern WONAPI::BigInteger g_00c7f368;	// HYPOTHESIS: the number one

// Encrypts a number with a random exponent that has no factor in common with m_0xd8 - 1; the
// result is a pair of numbers.
// FUNCTION: STARFLEETOP 0x006efe20
bool fn_006eed00_Object::fn_006efe20( const WONAPI::BigInteger& value, WONAPI::BigInteger* result )
{
	try
	{
		WONAPI::BigInteger order = m_0xd8.fn_006ed320( g_00c7f368 );
		WONAPI::BigInteger exponent;
		do
		{
			exponent.fn_006ed020( WONAPI::BigInteger( m_0xd8.fn_006ed100() - 1, m_0x00 ) );
			if ( !exponent.fn_006ed040( 0 ) )
				exponent.fn_006ed020( exponent.fn_006ed060( 0 ) );
		}
		while ( !exponent.fn_006ed080( order ).fn_006ed3e0( g_00c7f368 ) );

		result[0].fn_006ed020( m_0x118.fn_006ed110( exponent, m_0xd8, m_0x178, m_0x198 ) );
		result[1].fn_006ed020( m_0x138.fn_006ed110( exponent, m_0xd8, m_0x178, m_0x198 ).fn_006ed480( value, m_0xd8, m_0x178, m_0x198 ) );
		return true;
	}
	catch ( ... )
	{
		return false;
	}
}

// Decrypts the pair of numbers 0x006efe20 makes, with the private exponent m_0x158.
// FUNCTION: STARFLEETOP 0x006efff0
bool fn_006eed00_Object::fn_006efff0( const WONAPI::BigInteger& first, const WONAPI::BigInteger& second, WONAPI::BigInteger& result )
{
	try
	{
		result.fn_006ed020( second.fn_006ed480( first.fn_006ed110( m_0x158, m_0xd8, m_0x178, m_0x198 ).fn_006ed1a0( m_0xd8 ), m_0xd8, m_0x178, m_0x198 ) );
		return true;
	}
	catch ( ... )
	{
		return false;
	}
}
