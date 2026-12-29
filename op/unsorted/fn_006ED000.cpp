// Unit:      unsorted/fn_006ED000.cpp
// Functions: 0x006ed020 to 0x006ede10, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x006ed510
#define FN_005DA180_STRING_FN_006ED000	// MATCH-ONLY: the string's assign as 0x006ed560 expands it
#include <string.h>
#include "unsorted/WONAPI__BigInteger.h"
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/fn_006eaa00_object.h"

int fn_006eaa00( const fn_006eaa00_object* number );
bool fn_006eab50( const fn_006eaa00_object* number, int bit );
void fn_006eaba0( fn_006eaa00_object* number, int bit );
void fn_006eacf0( fn_006eaa00_object* to, const fn_006eaa00_object* from );
int fn_006eb750( const fn_006eaa00_object* a, const fn_006eaa00_object* b );



















void fn_006eb610( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eb6a0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006ebff0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006ec7c0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eca40( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
int fn_006ec5f0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a );
void fn_006eb8d0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, int count );
void fn_006ec800( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits, int param7 );
// 0x006ec4c0 raises a to the power of b modulo modulus; it is defined in unsorted/fn_006EC000.cpp,
// next to 0x006ec800.
void fn_006ec4c0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits );

// FUNCTION: STARFLEETOP 0x006ed020
WONAPI::BigInteger& WONAPI::BigInteger::fn_006ed020( const BigInteger& other )
{
	fn_006eacf0( (fn_006eaa00_object*)this, (const fn_006eaa00_object*)&other );
	return *this;
}

// FUNCTION: STARFLEETOP 0x006ed040
bool WONAPI::BigInteger::fn_006ed040( int bit ) const
{
	return fn_006eab50( (const fn_006eaa00_object*)this, bit );
}

// FUNCTION: STARFLEETOP 0x006ed060
WONAPI::BigInteger& WONAPI::BigInteger::fn_006ed060( int bit )
{
	fn_006eaba0( (fn_006eaa00_object*)this, bit );
	return *this;
}

// FUNCTION: STARFLEETOP 0x006ed080
WONAPI::BigInteger WONAPI::BigInteger::fn_006ed080( const BigInteger& other ) const
{
	BigInteger result;
	fn_006ec7c0( result, *this, other );
	return result;
}

// FUNCTION: STARFLEETOP 0x006ed100
int WONAPI::BigInteger::fn_006ed100() const throw()
{
	return fn_006eaa00( (const fn_006eaa00_object*)this );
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

// FUNCTION: STARFLEETOP 0x006ed3a0
int WONAPI::BigInteger::fn_006ed3a0( const BigInteger& other ) const
{
	return fn_006eb750( (const fn_006eaa00_object*)this, (const fn_006eaa00_object*)&other );
}

// FUNCTION: STARFLEETOP 0x006ed3c0
WONAPI::BigInteger& WONAPI::BigInteger::fn_006ed3c0( short count )
{
	fn_006eb8d0( *this, *this, count );
	return *this;
}

// FUNCTION: STARFLEETOP 0x006ed3e0
bool WONAPI::BigInteger::fn_006ed3e0( const BigInteger& other ) const
{
	return fn_006ed3a0( other ) == 0;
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

// The cipher's initial round keys and substitution tables.
extern const unsigned long g_007b9fb0[18];
extern const unsigned long g_007b9ff8[4][256];

// Sets the key, 5 to 56 bytes: makes the round keys and the four tables from it and keeps a copy.
// FUNCTION: STARFLEETOP 0x006ed560
bool fn_006ed560_object::fn_006ed560(const unsigned char *data, int size)
{
	unsigned long block[2] = { 0, 0 };
	unsigned long* tables[4] = { m_0x0000, m_0x0400, m_0x0800, m_0x0c00 };
	int i, j;

	if ( size < 5 || size > 56 )
	{
		m_0x10b0 = false;
		return false;
	}

	memcpy( m_0x1000, g_007b9fb0, sizeof( m_0x1000 ) );
	const unsigned long* table = g_007b9ff8[0];
	for ( i = 0; i < 4; i++ )
	{
		memcpy( tables[i], table, sizeof( g_007b9ff8[0] ) );
		table += 256;
	}

	int pos = 0;
	unsigned long word = 0;
	for ( i = 0; i < 18; i++ )
	{
		for ( j = 0; j < 4; j++ )
		{
			pos %= size;
			word = ( word << 8 ) | data[pos];
			pos++;
		}
		m_0x1000[i] ^= word;
	}

	fn_006ed860( block, 0, m_0x1000, 0 );
	for ( i = 0; i < 16; i += 2 )
		fn_006ed860( m_0x1000, i, m_0x1000, i + 2 );

	m_0x1068 = m_0x1000[0];
	m_0x106c = m_0x1000[1];
	m_0x1070 = m_0x1000[2];
	m_0x1074 = m_0x1000[3];
	m_0x1078 = m_0x1000[4];
	m_0x107c = m_0x1000[5];
	m_0x1080 = m_0x1000[6];
	m_0x1084 = m_0x1000[7];
	m_0x1088 = m_0x1000[8];
	m_0x108c = m_0x1000[9];
	m_0x1090 = m_0x1000[10];
	m_0x1094 = m_0x1000[11];
	m_0x1098 = m_0x1000[12];
	m_0x109c = m_0x1000[13];
	m_0x10a0 = m_0x1000[14];
	m_0x10a4 = m_0x1000[15];
	m_0x10a8 = m_0x1000[16];
	m_0x10ac = m_0x1000[17];

	fn_006ed860( m_0x1000, 16, m_0x0000, 0 );
	for ( i = 0; i < 4; i++ )
	{
		for ( j = 0; j < 254; j += 2 )
			fn_006ed860( tables[i], j, tables[i], j + 2 );
		if ( i < 3 )
			fn_006ed860( tables[i], 254, tables[i + 1], 0 );
	}

	m_0x10b0 = true;
	m1058._AssignGrow( (const char*)data, size );
	return true;
}

// Encrypts two words of a block cipher: sixteen rounds over the round keys and the four tables.
// FUNCTION: STARFLEETOP 0x006ed860
void fn_006ed560_object::fn_006ed860( const unsigned long* in, int inIndex, unsigned long* out, int outIndex )
{
	long left = in[inIndex] ^ m_0x1000[0];
	long right = in[inIndex + 1];
	for ( int i = 0; i < 16; )
	{
		right ^= ( ( m_0x0000[( left >> 24 ) & 0xff] + m_0x0400[( left >> 16 ) & 0xff] ) ^ m_0x0800[( left >> 8 ) & 0xff] ) + m_0x0c00[left & 0xff];
		right ^= m_0x1000[++i];
		left ^= ( ( m_0x0000[( right >> 24 ) & 0xff] + m_0x0400[( right >> 16 ) & 0xff] ) ^ m_0x0800[( right >> 8 ) & 0xff] ) + m_0x0c00[right & 0xff];
		left ^= m_0x1000[++i];
	}
	out[outIndex] = right ^ m_0x1000[17];
	out[outIndex + 1] = left;
}

// The four tables' mix of one word, for the rounds written out below.
#define MIX( x ) ( ( ( m_0x0000[( (x) >> 24 ) & 0xff] + m_0x0400[( (x) >> 16 ) & 0xff] ) ^ m_0x0800[( (x) >> 8 ) & 0xff] ) + m_0x0c00[(x) & 0xff] )

// Encrypts one block of eight bytes, the sixteen rounds written out.
// FUNCTION: STARFLEETOP 0x006ed940
void fn_006ed560_object::fn_006ed940(const unsigned char *in, unsigned char *out)
{
	unsigned long left = ( ( ( ( ( in[0] << 8 ) | in[1] ) << 8 ) | in[2] ) << 8 ) | in[3];
	unsigned long right = ( ( ( ( ( in[4] << 8 ) | in[5] ) << 8 ) | in[6] ) << 8 ) | in[7];
	left ^= m_0x1068;
	right ^= MIX( left ) ^ m_0x106c;
	left ^= MIX( right ) ^ m_0x1070;
	right ^= MIX( left ) ^ m_0x1074;
	left ^= MIX( right ) ^ m_0x1078;
	right ^= MIX( left ) ^ m_0x107c;
	left ^= MIX( right ) ^ m_0x1080;
	right ^= MIX( left ) ^ m_0x1084;
	left ^= MIX( right ) ^ m_0x1088;
	right ^= MIX( left ) ^ m_0x108c;
	left ^= MIX( right ) ^ m_0x1090;
	right ^= MIX( left ) ^ m_0x1094;
	left ^= MIX( right ) ^ m_0x1098;
	right ^= MIX( left ) ^ m_0x109c;
	left ^= MIX( right ) ^ m_0x10a0;
	right ^= MIX( left ) ^ m_0x10a4;
	left ^= MIX( right ) ^ m_0x10a8;
	right ^= m_0x10ac;
	*out++ = (unsigned char)( right >> 24 );
	*out++ = (unsigned char)( right >> 16 );
	*out++ = (unsigned char)( right >> 8 );
	*out++ = (unsigned char)right;
	*out++ = (unsigned char)( left >> 24 );
	*out++ = (unsigned char)( left >> 16 );
	*out++ = (unsigned char)( left >> 8 );
	*out++ = (unsigned char)left;
}

// Decrypts one block of eight bytes: the rounds of 0x006ed940 with the round keys in reverse order.
// FUNCTION: STARFLEETOP 0x006ede10
void fn_006ed560_object::fn_006ede10(const unsigned char *in, unsigned char *out)
{
	unsigned long left = ( ( ( ( ( in[0] << 8 ) | in[1] ) << 8 ) | in[2] ) << 8 ) | in[3];
	unsigned long right = ( ( ( ( ( in[4] << 8 ) | in[5] ) << 8 ) | in[6] ) << 8 ) | in[7];
	left ^= m_0x10ac;
	right ^= MIX( left ) ^ m_0x10a8;
	left ^= MIX( right ) ^ m_0x10a4;
	right ^= MIX( left ) ^ m_0x10a0;
	left ^= MIX( right ) ^ m_0x109c;
	right ^= MIX( left ) ^ m_0x1098;
	left ^= MIX( right ) ^ m_0x1094;
	right ^= MIX( left ) ^ m_0x1090;
	left ^= MIX( right ) ^ m_0x108c;
	right ^= MIX( left ) ^ m_0x1088;
	left ^= MIX( right ) ^ m_0x1084;
	right ^= MIX( left ) ^ m_0x1080;
	left ^= MIX( right ) ^ m_0x107c;
	right ^= MIX( left ) ^ m_0x1078;
	left ^= MIX( right ) ^ m_0x1074;
	right ^= MIX( left ) ^ m_0x1070;
	left ^= MIX( right ) ^ m_0x106c;
	right ^= m_0x1068;
	*out++ = (unsigned char)( right >> 24 );
	*out++ = (unsigned char)( right >> 16 );
	*out++ = (unsigned char)( right >> 8 );
	*out++ = (unsigned char)right;
	*out++ = (unsigned char)( left >> 24 );
	*out++ = (unsigned char)( left >> 16 );
	*out++ = (unsigned char)( left >> 8 );
	*out++ = (unsigned char)left;
}
