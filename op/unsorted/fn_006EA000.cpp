// Unit:      unsorted/fn_006EA000.cpp
// Functions: 0x006ea9e0 to 0x006eaf60, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

// HYPOTHESIS: a number held as 32-bit words, the lowest first; only these two members are known.
struct fn_006eaa00_object
{
	char m_00[0x14];
	unsigned long* m_14;
	char m_18[0x2];
	unsigned short m_1a;
};

// The number of bits in use.
// FUNCTION: STARFLEETOP 0x006eaa00
int fn_006eaa00( const fn_006eaa00_object* number )
{
	int count = number->m_1a;
	if( count == 0 )
		return 0;
	int bits = count * 32 - 32;
	unsigned long top = number->m_14[count - 1];
	while( top != 0 )
	{
		top >>= 1;
		bits++;
	}
	return bits;
}

// FUNCTION: STARFLEETOP 0x006eab50
bool fn_006eab50( const fn_006eaa00_object* number, int bit )
{
	int shift = bit % 32;
	bit /= 32;
	if( bit < number->m_1a && ( number->m_14[bit] & ( 1 << shift ) ) )
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x006eaba0
void fn_006eaba0( fn_006eaa00_object* number, int bit )
{
	int shift = bit % 32;
	bit /= 32;
	if( bit < number->m_1a )
		number->m_14[bit] |= 1 << shift;
}

// Copies words; the ranges may only be the same one.
// FUNCTION: STARFLEETOP 0x006eabe0
void fn_006eabe0( unsigned long* to, const unsigned long* from, unsigned int count )
{
	if( to != from )
		memcpy( to, from, count * 4 );
	else
		memmove( to, from, count * 4 );
}
