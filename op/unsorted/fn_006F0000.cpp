// Unit:      unsorted/fn_006F0000.cpp
// Functions: 0x006f00a8 to 0x006f0f10, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string's _Tidy at 0x005da20a is called by its claimed name
#define FN_005DA180_STRING_LIBRARY_TRAITS	// MATCH-ONLY: for <vector>
#define FN_005DA180_STRING_FN_006F0000	// MATCH-ONLY: the string's copy constructor expanded, its move called
#include "unsorted/fn_006eed00_Object.h"
#include "unsorted/fn_006f0280_object.h"
#include <vector>

extern WONAPI::BigInteger g_00c7f388;	// HYPOTHESIS: the number zero

// Verifies a signature, the pair first and second, of a value with the public numbers.
// HYPOTHESIS: not exact in the order of one pair of instructions: after the last comparison the
// original loads v's address for its destructor and then tests the result, this body the other way
// round.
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
// HYPOTHESIS: not exact in one test, the length's top bit: the original has test al, al and js, this
// body test al, 0x80 and jne.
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

// HYPOTHESIS: the class and the vector's element type are unknown.
class fn_006f0760_object
{
public:
	fn_006f0760_object();
	void fn_006f07b0();

	std::vector<unsigned char> field_0;
	// HYPOTHESIS: the state of an MD5 digest; only the members 0x006f07b0 writes are known.
	unsigned char	field_10[0x40];
	unsigned long	field_50[4];
	unsigned char	field_60[0x40];
	unsigned long	field_a0[2];
};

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
	field_a0[0] = 0;
	field_a0[1] = 0;
	field_50[1] = 0xefcdab89;
	field_50[2] = 0x98badcfe;
	field_50[3] = 0x10325476;
}

// HYPOTHESIS: a class that starts with a string of bytes still to be converted; perhaps the class of
// 0x006f0760. The result has a destructor; that it is a string is a guess.
class fn_006f07e0_object
{
public:
	std::basic_string<char> fn_006f07e0();
	std::basic_string<char> fn_006f0910( const std::basic_string<char>& bytes, unsigned int size );
	std::basic_string<char> fn_006f08e0( const std::basic_string<char>& bytes );
	void fn_006f0bd0( const std::basic_string<char>& bytes );
	void fn_006f0bf0( const char* data, unsigned int size );

	std::basic_string<char> field_0;
};

// Empties the string and converts what it held.
// HYPOTHESIS: not exact in one address, the string's new end: the original has the length as the
// base and the pointer as the index, this body the other way round.
// FUNCTION: STARFLEETOP 0x006f07e0
std::basic_string<char> fn_006f07e0_object::fn_006f07e0()
{
	std::basic_string<char> bytes( field_0 );
	field_0.erase();
	return fn_006f0910( bytes, bytes.size() );
}

// Takes the bytes in and converts them.
// HYPOTHESIS: not exact in one pair of instructions: before the call to 0x006f0bd0 the original
// pushes the argument and then copies this, this body the other way round.
// FUNCTION: STARFLEETOP 0x006f08e0
std::basic_string<char> fn_006f07e0_object::fn_006f08e0( const std::basic_string<char>& bytes )
{
	fn_006f0bd0( bytes );
	return fn_006f07e0();
}

// FUNCTION: STARFLEETOP 0x006f0bd0
void fn_006f07e0_object::fn_006f0bd0( const std::basic_string<char>& bytes )
{
	fn_006f0bf0( bytes.c_str(), bytes.size() );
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
