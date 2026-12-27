// Unit:      unsorted/fn_006F0000.cpp
// Functions: 0x006f00a8 to 0x006f0f10, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006eed00_Object.h"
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
	char fn_006f0370();
	char fn_006f04c0();

	int		field_0;
	int		field_4;
	int		field_8;
	int		field_c;
	int		field_10;
	char	field_14;
};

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

// HYPOTHESIS: the class and the vector's element type are unknown.
class fn_006f0760_object
{
public:
	fn_006f0760_object();
	void fn_006f07b0();

	std::vector<unsigned char> field_0;
};

// FUNCTION: STARFLEETOP 0x006f0760
fn_006f0760_object::fn_006f0760_object()
{
	fn_006f07b0();
}
