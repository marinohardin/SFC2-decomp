// Unit:      unsorted/fn_006F0000.cpp
// Functions: 0x006f00a8 to 0x006f0f10, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string's _Tidy at 0x005da20a is called by its claimed name
#define FN_005DA180_STRING_LIBRARY_TRAITS	// MATCH-ONLY: for <vector>
#define FN_005DA180_STRING_FN_006F0000	// MATCH-ONLY: the string's copy constructor expanded, its move called
#define FN_005DA180_STRING_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x006f0760
#include "unsorted/fn_006eed00_Object.h"
#include "unsorted/fn_006f0280_object.h"
#include "unsorted/fn_006f0760_object.h"
#include "unsorted/fn_006eaa00_object.h"
#include <string.h>
#include <vector>

// HYPOTHESIS: packs the bytes into count words.
void dc_PackBytesIntoWords( const char* in, int inIndex, unsigned long* out, int outIndex, int count );

extern WONAPI::BigInteger g_00c7f388;	// HYPOTHESIS: the number zero

// Verifies a signature, the pair first and second, of a value with the public numbers.
// FUNCTION: STARFLEETOP 0x006f00d0
bool fn_006eed00_Object::fn_006f00d0( const WONAPI::BigInteger& value, const WONAPI::BigInteger& first, const WONAPI::BigInteger& second )
{
	try
	{
		if ( first.fn_006ed3a0( g_00c7f388 ) != 0 )
		{
			WONAPI::BigInteger u1 = m_0x118.fn_006ed110( second, m_0xd8, m_0x178, m_0x198 );
			WONAPI::BigInteger u2 = m_0x138.fn_006ed110( first, m_0xd8, m_0x178, m_0x198 );
			WONAPI::BigInteger v;
			v.fn_006ed020( u1.fn_006ed480( u2, m_0xd8, m_0x178, m_0x198 ) );
			v.fn_006ed020( v.fn_006ed2a0( value ) );
			v.fn_006ed020( v.fn_006ed220( m_0xf8 ) );
			if ( first.fn_006ed3a0( v ) == 0 )
				return true;
		}
	}
	catch ( ... )
	{
	}
	return false;
}

// Copies the bytes; with the flag it also steps over a sequence's tag (0x30) and its length.
// FUNCTION: STARFLEETOP 0x006f0280
fn_006f0280_object::fn_006f0280_object( const unsigned char * data, int size, bool flag )
	: m_0x00( (const char*)data, size ), m_0x10( 0 ), m_0x14( true )
{
	if ( flag && fn_006f0370() == 0x30 )
		fn_006f04c0();
}

// Returns the next byte and steps over it; 0 at the end, which clears m_0x14.
// FUNCTION: STARFLEETOP 0x006f0370
unsigned char fn_006f0280_object::fn_006f0370()
{
	if ( m_0x00.size() > m_0x10 )
		return m_0x00._AtExpanded( m_0x10++ );
	m_0x14 = false;
	return 0;
}

// Returns the next byte without stepping over it; 0 at the end, which clears m_0x14.
// FUNCTION: STARFLEETOP 0x006f0420
unsigned char fn_006f0280_object::fn_006f0420()
{
	unsigned int index = m_0x10;
	if ( m_0x00.size() > index )
	{
		const char& next = m_0x00._AtExpanded( index );
		return next;
	}
	m_0x14 = false;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006f04c0
char fn_006f0280_object::fn_006f04c0()
{
	unsigned char first = fn_006f0370();
	if (first & 0x80)
	{
		int count = first & 0x7f;
		if (m_0x00.size() - m_0x10 >= (unsigned int)count)
		{
			char next = fn_006f0370();
			while (next == 0 && count > 1)
			{
				count--;
				next = fn_006f0370();
			}
			switch (count)
			{
			case 0:
				return 0;
			case 2:
				fn_006f0370();
			case 1:
				return m_0x14;
			}
		}
		return 0;
	}
	return m_0x14;
}

// Reads an integer of size bytes, without the zero bytes at its front.
// FUNCTION: STARFLEETOP 0x006f0520
bool fn_006f0280_object::fn_006f0520( int size, WONAPI::BigInteger& value )
{
	if ( !m_0x14 )
		return false;
	if ( m_0x00.size() <= m_0x10 )
		return false;
	fn_006f0420();
	while ( size > 0 && fn_006f0420() == 0 )
	{
		m_0x10++;
		size--;
	}
	std::basic_string<char> bytes( std::basic_string<char>::_growCalled, size, 0 );
	for ( int i = 0; i < size; i++ )
		bytes[i] = fn_006f0370();
	( (fn_006eaa00_object&)value ).fn_006eaf60( (const fn_006eaa30_string&)bytes );
	return m_0x14;
}

// Reads the next DER-encoded integer: the tag 2, a length of one byte or of one or two more, and
// the bytes.
// FUNCTION: STARFLEETOP 0x006f06b0
bool fn_006f0280_object::fn_006f06b0( WONAPI::BigInteger& value )
{
	if ( !m_0x14 )
		return false;
	if ( fn_006f0370() != 2 )
		return false;
	int size;
	if ( ( fn_006f0420() & 0x80 ) == 0 )
		size = fn_006f0370();
	else
	{
		int count = fn_006f0370() & 0x7f;
		if ( count > 2 )
			return false;
		size = fn_006f0370();
		if ( count > 1 )
			size = ( size << 8 ) | fn_006f0370();
	}
	return fn_006f0520( size, value );
}














// FUNCTION: STARFLEETOP 0x006f0760
fn_006f0760_object::fn_006f0760_object()
{
	fn_006f07b0();
}

// Sets the MD5 starting state and clears the count.
// FUNCTION: STARFLEETOP 0x006f07b0
void fn_006f0760_object::fn_006f07b0()
{
	field_50[0] = 0x67452301;
	field_a0 = 0;
	field_50[1] = 0xefcdab89;
	field_50[2] = 0x98badcfe;
	field_50[3] = 0x10325476;
}















// Empties the string and converts what it held.
// FUNCTION: STARFLEETOP 0x006f07e0
fn_006f0760_bytes fn_006f0760_object::fn_006f07e0()
{
	std::basic_string<char> bytes( field_0 );
	field_0.erase();
	return fn_006f0910( bytes, bytes.size() );
}

// Takes the bytes in and converts them.
// FUNCTION: STARFLEETOP 0x006f08e0
fn_006f0760_bytes fn_006f0760_object::fn_006f08e0( const fn_006f0760_bytes& bytes )
{
	fn_006f0bd0( bytes );
	return fn_006f07e0();
}

// Pads the last block, puts the count of bits at its end and returns the sixteen bytes of the state.
// FUNCTION: STARFLEETOP 0x006f0910
fn_006f0760_bytes fn_006f0760_object::fn_006f0910( const fn_006f0760_bytes& bytes, int size )
{
	if ( size != 0 )
		memcpy( field_60, bytes.c_str(), size );
	field_60[size++] = 0x80;
	if ( size > 56 )
	{
		for ( ; size < 64; size++ )
			field_60[size] = 0;
		dc_PackBytesIntoWords( (const char*)field_60, 0, field_10, 0, 16 );
		fn_006f0f10( field_10 );
		size = 0;
	}
	for ( ; size < 56; size++ )
		field_60[size] = 0;
	dc_PackBytesIntoWords( (const char*)field_60, 0, field_10, 0, 14 );
	field_10[14] = (unsigned long)field_a0;
	field_10[15] = (unsigned long)( field_a0 >> 32 );
	fn_006f0f10( field_10 );
	fn_006f0760_bytes digest( fn_006f0760_bytes::_tidyCalled, 16, 0 );
	int next = 0;
	for ( int i = 0; i < 4; i++ )
	{
		int word = field_50[i];
		digest[next++] = (char)word;
		digest.fn_006dc010_at( next++ ) = (char)( word >> 8 );
		digest[next++] = (char)( word >> 16 );
		digest.fn_006dc010_at( next++ ) = (char)( word >> 24 );
	}
	fn_006f07b0();
	return fn_006f0760_bytes( fn_006f0760_bytes::_tidyCalled, digest );
}

// FUNCTION: STARFLEETOP 0x006f0bd0
void fn_006f0760_object::fn_006f0bd0( const fn_006f0760_bytes& bytes )
{
	fn_006f0bf0( bytes.c_str(), bytes.size() );
}

// Counts the bytes and takes them in, block by block; what is left waits in the string.
// HYPOTHESIS: not exact in one pair of loads, in each of the four appends: the original loads the
// string's pointer and then adds its length, this body the length and then the pointer. The order of
// the operands in the source, locals for either and other copy loops do not change it.
// FUNCTION: STARFLEETOP 0x006f0bf0
void fn_006f0760_object::fn_006f0bf0( const char* data, int size )
{
	int left = size;
	__int64 count = field_a0 & 0xffffffff;
	int i = 0;
	field_a0 += size * 8;
	int index = (int)( count >> 3 ) & 0x3f;
	if ( index != 0 )
	{
		if ( index + size >= 64 )
		{
			field_0._AppendCalls( data, 64 - index );
			fn_006f0ef0();
			i += 64 - index;
			left = index + size - 64;
		}
		else
		{
			field_0._AppendCalls( data, size );
			return;
		}
	}
	if ( left >= 64 )
	{
		do
		{
			field_0._AppendCalls( data + i, 64 );
			fn_006f0ef0();
			i += 64;
			left -= 64;
		}
		while ( left >= 64 );
	}
	field_0._AppendCalls( data + i, left );
}

// The four steps of MD5's rounds: 0x006f0df0, 0x006f0e30, 0x006f0e70 and 0x006f0eb0.
// FUNCTION: STARFLEETOP 0x006f0df0
unsigned long fn_006f0df0( unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, int s, unsigned long ac )
{
	a += ( ( ( c ^ d ) & b ) ^ d ) + x + ac;
	return ( ( a << s ) | ( a >> -s ) ) + b;
}

// FUNCTION: STARFLEETOP 0x006f0e30
unsigned long fn_006f0e30( unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, int s, unsigned long ac )
{
	a += ( ( ( b ^ c ) & d ) ^ c ) + x + ac;
	return ( ( a << s ) | ( a >> -s ) ) + b;
}

// FUNCTION: STARFLEETOP 0x006f0e70
unsigned long fn_006f0e70( unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, int s, unsigned long ac )
{
	a += ( b ^ c ^ d ) + x + ac;
	return ( ( a << s ) | ( a >> -s ) ) + b;
}

// FUNCTION: STARFLEETOP 0x006f0eb0
unsigned long fn_006f0eb0( unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long x, int s, unsigned long ac )
{
	a += ( ( ~d | b ) ^ c ) + x + ac;
	return ( ( a << s ) | ( a >> -s ) ) + b;
}

// FUNCTION: STARFLEETOP 0x006f0ef0
void fn_006f0760_object::fn_006f0ef0()
{
	dc_LoadBlock();
	fn_006f0f10( field_10 );
}

// Takes one block of sixteen words into the state: MD5's 64 steps.
// FUNCTION: STARFLEETOP 0x006f0f10
void fn_006f0760_object::fn_006f0f10( const unsigned long* x )
{
	unsigned long a = field_50[0];
	unsigned long b = field_50[1];
	unsigned long c = field_50[2];
	unsigned long d = field_50[3];
	a = fn_006f0df0( a, b, c, d, x[0], 7, 0xd76aa478 );
	d = fn_006f0df0( d, a, b, c, x[1], 12, 0xe8c7b756 );
	c = fn_006f0df0( c, d, a, b, x[2], 17, 0x242070db );
	b = fn_006f0df0( b, c, d, a, x[3], 22, 0xc1bdceee );
	a = fn_006f0df0( a, b, c, d, x[4], 7, 0xf57c0faf );
	d = fn_006f0df0( d, a, b, c, x[5], 12, 0x4787c62a );
	c = fn_006f0df0( c, d, a, b, x[6], 17, 0xa8304613 );
	b = fn_006f0df0( b, c, d, a, x[7], 22, 0xfd469501 );
	a = fn_006f0df0( a, b, c, d, x[8], 7, 0x698098d8 );
	d = fn_006f0df0( d, a, b, c, x[9], 12, 0x8b44f7af );
	c = fn_006f0df0( c, d, a, b, x[10], 17, 0xffff5bb1 );
	b = fn_006f0df0( b, c, d, a, x[11], 22, 0x895cd7be );
	a = fn_006f0df0( a, b, c, d, x[12], 7, 0x6b901122 );
	d = fn_006f0df0( d, a, b, c, x[13], 12, 0xfd987193 );
	c = fn_006f0df0( c, d, a, b, x[14], 17, 0xa679438e );
	b = fn_006f0df0( b, c, d, a, x[15], 22, 0x49b40821 );

	a = fn_006f0e30( a, b, c, d, x[1], 5, 0xf61e2562 );
	d = fn_006f0e30( d, a, b, c, x[6], 9, 0xc040b340 );
	c = fn_006f0e30( c, d, a, b, x[11], 14, 0x265e5a51 );
	b = fn_006f0e30( b, c, d, a, x[0], 20, 0xe9b6c7aa );
	a = fn_006f0e30( a, b, c, d, x[5], 5, 0xd62f105d );
	d = fn_006f0e30( d, a, b, c, x[10], 9, 0x02441453 );
	c = fn_006f0e30( c, d, a, b, x[15], 14, 0xd8a1e681 );
	b = fn_006f0e30( b, c, d, a, x[4], 20, 0xe7d3fbc8 );
	a = fn_006f0e30( a, b, c, d, x[9], 5, 0x21e1cde6 );
	d = fn_006f0e30( d, a, b, c, x[14], 9, 0xc33707d6 );
	c = fn_006f0e30( c, d, a, b, x[3], 14, 0xf4d50d87 );
	b = fn_006f0e30( b, c, d, a, x[8], 20, 0x455a14ed );
	a = fn_006f0e30( a, b, c, d, x[13], 5, 0xa9e3e905 );
	d = fn_006f0e30( d, a, b, c, x[2], 9, 0xfcefa3f8 );
	c = fn_006f0e30( c, d, a, b, x[7], 14, 0x676f02d9 );
	b = fn_006f0e30( b, c, d, a, x[12], 20, 0x8d2a4c8a );

	a = fn_006f0e70( a, b, c, d, x[5], 4, 0xfffa3942 );
	d = fn_006f0e70( d, a, b, c, x[8], 11, 0x8771f681 );
	c = fn_006f0e70( c, d, a, b, x[11], 16, 0x6d9d6122 );
	b = fn_006f0e70( b, c, d, a, x[14], 23, 0xfde5380c );
	a = fn_006f0e70( a, b, c, d, x[1], 4, 0xa4beea44 );
	d = fn_006f0e70( d, a, b, c, x[4], 11, 0x4bdecfa9 );
	c = fn_006f0e70( c, d, a, b, x[7], 16, 0xf6bb4b60 );
	b = fn_006f0e70( b, c, d, a, x[10], 23, 0xbebfbc70 );
	a = fn_006f0e70( a, b, c, d, x[13], 4, 0x289b7ec6 );
	d = fn_006f0e70( d, a, b, c, x[0], 11, 0xeaa127fa );
	c = fn_006f0e70( c, d, a, b, x[3], 16, 0xd4ef3085 );
	b = fn_006f0e70( b, c, d, a, x[6], 23, 0x04881d05 );
	a = fn_006f0e70( a, b, c, d, x[9], 4, 0xd9d4d039 );
	d = fn_006f0e70( d, a, b, c, x[12], 11, 0xe6db99e5 );
	c = fn_006f0e70( c, d, a, b, x[15], 16, 0x1fa27cf8 );
	b = fn_006f0e70( b, c, d, a, x[2], 23, 0xc4ac5665 );

	a = fn_006f0eb0( a, b, c, d, x[0], 6, 0xf4292244 );
	d = fn_006f0eb0( d, a, b, c, x[7], 10, 0x432aff97 );
	c = fn_006f0eb0( c, d, a, b, x[14], 15, 0xab9423a7 );
	b = fn_006f0eb0( b, c, d, a, x[5], 21, 0xfc93a039 );
	a = fn_006f0eb0( a, b, c, d, x[12], 6, 0x655b59c3 );
	d = fn_006f0eb0( d, a, b, c, x[3], 10, 0x8f0ccc92 );
	c = fn_006f0eb0( c, d, a, b, x[10], 15, 0xffeff47d );
	b = fn_006f0eb0( b, c, d, a, x[1], 21, 0x85845dd1 );
	a = fn_006f0eb0( a, b, c, d, x[8], 6, 0x6fa87e4f );
	d = fn_006f0eb0( d, a, b, c, x[15], 10, 0xfe2ce6e0 );
	c = fn_006f0eb0( c, d, a, b, x[6], 15, 0xa3014314 );
	b = fn_006f0eb0( b, c, d, a, x[13], 21, 0x4e0811a1 );
	a = fn_006f0eb0( a, b, c, d, x[4], 6, 0xf7537e82 );
	d = fn_006f0eb0( d, a, b, c, x[11], 10, 0xbd3af235 );
	c = fn_006f0eb0( c, d, a, b, x[2], 15, 0x2ad7d2bb );
	b = fn_006f0eb0( b, c, d, a, x[9], 21, 0xeb86d391 );

	field_50[0] += a;
	field_50[1] += b;
	field_50[2] += c;
	field_50[3] += d;
}
