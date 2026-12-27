// Unit:      unsorted/fn_006EB000.cpp
// Functions: 0x006eb040 to 0x006ebff0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006eaa00_object.h"

// Sets the number to one.
// FUNCTION: STARFLEETOP 0x006eb060
void fn_006eb060( fn_006eaa00_object* number )
{
	number->m_14[0] = 1;
	number->m_1c = 0;
	number->m_1a = 1;
}

// Multiplies `count` words by one word; the result has one word more.
// FUNCTION: STARFLEETOP 0x006eb2b0
void fn_006eb2b0( unsigned long* to, const unsigned long* from, unsigned long factor, int count )
{
	unsigned long carry = 0;
	int i;
	for( i = 0; i < count; i++ )
	{
		unsigned __int64 value = (unsigned __int64)from[i] * factor + carry;
		to[i] = (unsigned long)value;
		carry = (unsigned long)( value >> 32 );
	}
	to[i] = carry;
}

// Compares two numbers' words: 1, -1 or 0. The one with more words is the larger.
// HYPOTHESIS: where the counts differ the original keeps the result in edx before it returns it.
// FUNCTION: STARFLEETOP 0x006eb310
int fn_006eb310( const unsigned long* a, const unsigned long* b, int countA, int countB )
{
	if( countA != countB )
		return ( countA > countB ) * 2 - 1;
	for( int i = countA - 1; i >= 0; i-- )
	{
		if( a[i] != b[i] )
			return a[i] > b[i] ? 1 : -1;
	}
	return 0;
}
