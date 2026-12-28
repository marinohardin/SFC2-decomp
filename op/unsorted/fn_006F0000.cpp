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
#include <string.h>
#include <vector>

// HYPOTHESIS: packs the bytes into count words.
void fn_006f1a80( const char* in, int inIndex, unsigned long* out, int outIndex, int count );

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

// HYPOTHESIS: a reader over a byte buffer; 0x006f0370 returns the next byte and keeps it in field_14.
class fn_006f04c0_object
{
public:
	unsigned char fn_006f0370();
	char fn_006f04c0();

	int		field_0;
	int		field_4;
	int		field_8;
	int		field_c;
	int		field_10;
	char	field_14;
};

// Copies the bytes; with the flag it also steps over a sequence's tag (0x30) and its length.
// HYPOTHESIS: not exact in two places: before the call to 0x005da242 the original loads ecx and then
// pushes the size, this body the other way round, and it loads that ecx once, ahead of the branch
// that leads to this call or to the first call of 0x005da20a.
// FUNCTION: STARFLEETOP 0x006f0280
fn_006f0280_object::fn_006f0280_object( const unsigned char * data, int size, bool flag )
	: m_0x00( (const char*)data, size ), m_0x10( 0 ), m_0x14( true )
{
	// HYPOTHESIS: fn_006f04c0_object is this same class; two members are claimed under that name.
	fn_006f04c0_object* reader = (fn_006f04c0_object*)this;
	if ( flag && reader->fn_006f0370() == 0x30 )
		reader->fn_006f04c0();
}

// Returns the next byte and steps over it; 0 at the end, which clears m_0x14.
// HYPOTHESIS: not exact in one pair of instructions: before the call to 0x005da242 the original
// loads ecx and then pushes the size, this body the other way round.
// FUNCTION: STARFLEETOP 0x006f0370
unsigned char fn_006f04c0_object::fn_006f0370()
{
	fn_006f0280_object* reader = (fn_006f0280_object*)this;
	if ( reader->m_0x00.size() > reader->m_0x10 )
		return reader->m_0x00._AtExpanded( reader->m_0x10++ );
	reader->m_0x14 = false;
	return 0;
}

// Returns the next byte without stepping over it; 0 at the end, which clears m_0x14.
// HYPOTHESIS: not exact in the same pair of instructions as 0x006f0370.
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

// HYPOTHESIS: the test of the first byte's sign differs in one instruction (jge for the exe's jns).
// FUNCTION: STARFLEETOP 0x006f04c0
char fn_006f04c0_object::fn_006f04c0()
{
	char first = fn_006f0370();
	if (first < 0)
	{
		int count = first & 0x7f;
		if ((unsigned int)(field_8 - field_10) >= (unsigned int)count)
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
				return field_14;
			}
		}
		return 0;
	}
	return field_14;
}

// Reads the next DER-encoded integer: the tag 2, a length of one byte or of one or two more, and
// the bytes.
// FUNCTION: STARFLEETOP 0x006f06b0
bool fn_006f0280_object::fn_006f06b0( WONAPI::BigInteger& value )
{
	fn_006f04c0_object* reader = (fn_006f04c0_object*)this;
	if ( !m_0x14 )
		return false;
	if ( reader->fn_006f0370() != 2 )
		return false;
	int size;
	if ( ( fn_006f0420() & 0x80 ) == 0 )
		size = reader->fn_006f0370();
	else
	{
		int count = reader->fn_006f0370() & 0x7f;
		if ( count > 2 )
			return false;
		size = reader->fn_006f0370();
		if ( count > 1 )
			size = ( size << 8 ) | reader->fn_006f0370();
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
		fn_006f1a80( (const char*)field_60, 0, field_10, 0, 16 );
		fn_006f0f10( field_10 );
		size = 0;
	}
	for ( ; size < 56; size++ )
		field_60[size] = 0;
	fn_006f1a80( (const char*)field_60, 0, field_10, 0, 14 );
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
	fn_006f1980();
	fn_006f0f10( field_10 );
}

// Takes one block of sixteen words into the state: MD5's 64 steps.
// HYPOTHESIS: not exact in two places: before the first call the original has x0 in ecx and d0 in
// eax, this body the other way round, and at the end the original adds b and c into the registers
// that hold b0 and c0 and stores all four sums last, this body adds b0 and c0 into b and c.
// FUNCTION: STARFLEETOP 0x006f0f10
void fn_006f0760_object::fn_006f0f10( const unsigned long* x )
{
	unsigned long a, b, c, d;
	unsigned long d0 = field_50[3];
	unsigned long c0 = field_50[2];
	unsigned long b0 = field_50[1];
	unsigned long a0 = field_50[0];
	unsigned long x0 = x[0];
	a = fn_006f0df0( a0, b0, c0, d0, x0, 7, 0xd76aa478 );
	unsigned long x1 = x[1];
	d = fn_006f0df0( field_50[3], a, b0, c0, x1, 12, 0xe8c7b756 );
	unsigned long x2 = x[2];
	c = fn_006f0df0( c0, d, a, b0, x2, 17, 0x242070db );
	unsigned long x3 = x[3];
	b = fn_006f0df0( b0, c, d, a, x3, 22, 0xc1bdceee );
	unsigned long x4 = x[4];
	a = fn_006f0df0( a, b, c, d, x4, 7, 0xf57c0faf );
	unsigned long x5 = x[5];
	d = fn_006f0df0( d, a, b, c, x5, 12, 0x4787c62a );
	unsigned long x6 = x[6];
	c = fn_006f0df0( c, d, a, b, x6, 17, 0xa8304613 );
	unsigned long x7 = x[7];
	b = fn_006f0df0( b, c, d, a, x7, 22, 0xfd469501 );
	unsigned long x8 = x[8];
	a = fn_006f0df0( a, b, c, d, x8, 7, 0x698098d8 );
	unsigned long x9 = x[9];
	d = fn_006f0df0( d, a, b, c, x9, 12, 0x8b44f7af );
	unsigned long x10 = x[10];
	c = fn_006f0df0( c, d, a, b, x10, 17, 0xffff5bb1 );
	unsigned long x11 = x[11];
	b = fn_006f0df0( b, c, d, a, x11, 22, 0x895cd7be );
	unsigned long x12 = x[12];
	a = fn_006f0df0( a, b, c, d, x12, 7, 0x6b901122 );
	unsigned long x13 = x[13];
	d = fn_006f0df0( d, a, b, c, x13, 12, 0xfd987193 );
	unsigned long x14 = x[14];
	c = fn_006f0df0( c, d, a, b, x14, 17, 0xa679438e );
	unsigned long x15 = x[15];
	b = fn_006f0df0( b, c, d, a, x15, 22, 0x49b40821 );

	a = fn_006f0e30( a, b, c, d, x1, 5, 0xf61e2562 );
	d = fn_006f0e30( d, a, b, c, x6, 9, 0xc040b340 );
	c = fn_006f0e30( c, d, a, b, x11, 14, 0x265e5a51 );
	b = fn_006f0e30( b, c, d, a, x0, 20, 0xe9b6c7aa );
	a = fn_006f0e30( a, b, c, d, x5, 5, 0xd62f105d );
	d = fn_006f0e30( d, a, b, c, x10, 9, 0x02441453 );
	c = fn_006f0e30( c, d, a, b, x15, 14, 0xd8a1e681 );
	b = fn_006f0e30( b, c, d, a, x4, 20, 0xe7d3fbc8 );
	a = fn_006f0e30( a, b, c, d, x9, 5, 0x21e1cde6 );
	d = fn_006f0e30( d, a, b, c, x14, 9, 0xc33707d6 );
	c = fn_006f0e30( c, d, a, b, x3, 14, 0xf4d50d87 );
	b = fn_006f0e30( b, c, d, a, x8, 20, 0x455a14ed );
	a = fn_006f0e30( a, b, c, d, x13, 5, 0xa9e3e905 );
	d = fn_006f0e30( d, a, b, c, x2, 9, 0xfcefa3f8 );
	c = fn_006f0e30( c, d, a, b, x7, 14, 0x676f02d9 );
	b = fn_006f0e30( b, c, d, a, x12, 20, 0x8d2a4c8a );

	a = fn_006f0e70( a, b, c, d, x5, 4, 0xfffa3942 );
	d = fn_006f0e70( d, a, b, c, x8, 11, 0x8771f681 );
	c = fn_006f0e70( c, d, a, b, x11, 16, 0x6d9d6122 );
	b = fn_006f0e70( b, c, d, a, x14, 23, 0xfde5380c );
	a = fn_006f0e70( a, b, c, d, x1, 4, 0xa4beea44 );
	d = fn_006f0e70( d, a, b, c, x4, 11, 0x4bdecfa9 );
	c = fn_006f0e70( c, d, a, b, x7, 16, 0xf6bb4b60 );
	b = fn_006f0e70( b, c, d, a, x10, 23, 0xbebfbc70 );
	a = fn_006f0e70( a, b, c, d, x13, 4, 0x289b7ec6 );
	d = fn_006f0e70( d, a, b, c, x0, 11, 0xeaa127fa );
	c = fn_006f0e70( c, d, a, b, x3, 16, 0xd4ef3085 );
	b = fn_006f0e70( b, c, d, a, x6, 23, 0x04881d05 );
	a = fn_006f0e70( a, b, c, d, x9, 4, 0xd9d4d039 );
	d = fn_006f0e70( d, a, b, c, x12, 11, 0xe6db99e5 );
	c = fn_006f0e70( c, d, a, b, x15, 16, 0x1fa27cf8 );
	b = fn_006f0e70( b, c, d, a, x2, 23, 0xc4ac5665 );

	a = fn_006f0eb0( a, b, c, d, x0, 6, 0xf4292244 );
	d = fn_006f0eb0( d, a, b, c, x7, 10, 0x432aff97 );
	c = fn_006f0eb0( c, d, a, b, x14, 15, 0xab9423a7 );
	b = fn_006f0eb0( b, c, d, a, x5, 21, 0xfc93a039 );
	a = fn_006f0eb0( a, b, c, d, x12, 6, 0x655b59c3 );
	d = fn_006f0eb0( d, a, b, c, x3, 10, 0x8f0ccc92 );
	c = fn_006f0eb0( c, d, a, b, x10, 15, 0xffeff47d );
	b = fn_006f0eb0( b, c, d, a, x1, 21, 0x85845dd1 );
	a = fn_006f0eb0( a, b, c, d, x8, 6, 0x6fa87e4f );
	d = fn_006f0eb0( d, a, b, c, x15, 10, 0xfe2ce6e0 );
	c = fn_006f0eb0( c, d, a, b, x6, 15, 0xa3014314 );
	b = fn_006f0eb0( b, c, d, a, x13, 21, 0x4e0811a1 );
	a = fn_006f0eb0( a, b, c, d, x4, 6, 0xf7537e82 );
	d = fn_006f0eb0( d, a, b, c, x11, 10, 0xbd3af235 );
	c = fn_006f0eb0( c, d, a, b, x2, 15, 0x2ad7d2bb );
	b = fn_006f0eb0( b, c, d, a, x9, 21, 0xeb86d391 );

	field_50[0] += a;
	field_50[1] = b0 + b;
	field_50[2] = c0 + c;
	field_50[3] += d;
}
