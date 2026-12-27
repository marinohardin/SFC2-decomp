// Unit:      unsorted/fn_006ED000.cpp
// Functions: 0x006ed020 to 0x006ede10, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/WONAPI__BigInteger.h"
#include "unsorted/fn_006ed560_object.h"





















void fn_006eb610( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eb6a0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006ebff0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006ec7c0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eca40( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
int fn_006ec5f0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a );
void fn_006eb8d0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, int count );
void fn_006ec800( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits, int param7 );
// HYPOTHESIS: 0x006ec4c0 is not written yet; the parameters are what 0x006ed110 passes, with the
// types and names of 0x006ec800's.
void fn_006ec4c0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits );

// FUNCTION: STARFLEETOP 0x006ed080
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed080( const BigInteger& other ) const
{
	BigInteger result;
	fn_006ec7c0( result, *this, other );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed110
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed110( const BigInteger& other, const BigInteger& modulus, const BigInteger& reciprocal, short bits ) const
{
	BigInteger result;
	fn_006ec4c0( result, *this, other, modulus, reciprocal, bits );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed1a0
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed1a0( const BigInteger& other ) const
{
	BigInteger result;
	fn_006eca40( result, *this, other );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed220
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed220( const BigInteger& other ) const
{
	BigInteger result;
	fn_006ebff0( result, *this, other );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed2a0
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed2a0( const BigInteger& other ) const
{
	BigInteger result;
	fn_006eb610( result, *this, other );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed320
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed320( const BigInteger& other ) const
{
	BigInteger result;
	fn_006eb6a0( result, *this, other );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed3c0
WONAPI::BigInteger& WONAPI::BigInteger::fn_006ed3c0( short count )
{
	fn_006eb8d0( *this, *this, count );
	return *this;
}

// FUNCTION: STARFLEETOP 0x006ed400
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed400( int& bits ) const
{
	BigInteger result;
	bits = fn_006ec5f0( result, *this );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed480
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed480( const BigInteger& other, const BigInteger& modulus, const BigInteger& reciprocal, short bits ) const
{
	BigInteger result;
	fn_006ec800( result, *this, other, modulus, reciprocal, bits, 0 );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed510
fn_006ed560_object::fn_006ed560_object()
{
	m_0x10b0 = 0;
}
