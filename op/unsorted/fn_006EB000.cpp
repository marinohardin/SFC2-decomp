// Unit:      unsorted/fn_006EB000.cpp
// Functions: 0x006eb040 to 0x006ebff0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006eaa00_object.h"

namespace WONAPI { class BigInteger; }

void fn_006eacf0( fn_006eaa00_object* to, const fn_006eaa00_object* from );
void fn_006ead20( fn_006eaa00_object* number, int size, bool keep );
int fn_006eb7a0( const fn_006eaa00_object* a, const fn_006eaa00_object* b );
void fn_006eb9b0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
// HYPOTHESIS: the last parameter's type; its callers here pass 1.
void fn_006eba20( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, bool a4 );

// Sets the number to one.
// FUNCTION: STARFLEETOP 0x006eb060
void fn_006eb060( fn_006eaa00_object* number )
{
	number->m_14[0] = 1;
	number->m_1c = 0;
	number->m_1a = 1;
}

// Adds two numbers' words and returns how many the sum has.
// FUNCTION: STARFLEETOP 0x006eb080
int fn_006eb080( unsigned long* to, const unsigned long* a, const unsigned long* b, int countA, int countB )
{
	if( countA < countB )
		return fn_006eb080( to, b, a, countB, countA );
	unsigned long carry = 0;
	int i;
	for( i = 0; i < countB; i++ )
	{
		unsigned __int64 value = (unsigned __int64)a[i] + b[i] + carry;
		to[i] = (unsigned long)value;
		carry = (unsigned long)( value >> 32 );
	}
	for( ; i < countA; i++ )
	{
		unsigned __int64 value = (unsigned __int64)a[i] + carry;
		to[i] = (unsigned long)value;
		carry = (unsigned long)( value >> 32 );
	}
	if( carry != 0 )
	{
		to[i] = carry;
		return i + 1;
	}
	return i;
}

// Subtracts the shorter number's words from the longer's and returns the borrow that is left.
// FUNCTION: STARFLEETOP 0x006eb140
int fn_006eb140( unsigned long* to, const unsigned long* a, const unsigned long* b, int countA, int countB )
{
	if( countA < countB )
		return fn_006eb140( to, b, a, countB, countA );
	int borrow = 0;
	int i;
	for( i = 0; i < countB; i++ )
	{
		unsigned __int64 value = (unsigned __int64)a[i] - b[i] - (unsigned long)borrow;
		to[i] = (unsigned long)value;
		borrow = -(int)( value >> 32 );
	}
	for( ; i < countA; i++ )
	{
		unsigned __int64 value = (unsigned __int64)a[i] - (unsigned long)borrow;
		to[i] = (unsigned long)value;
		borrow = -(int)( value >> 32 );
	}
	return borrow;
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

// Returns how many of the words are in use: the zero words at the top do not count.
// FUNCTION: STARFLEETOP 0x006eb5f0
int fn_006eb5f0( const unsigned long* words, int count )
{
	while( count > 0 && words[count - 1] == 0 )
		count--;
	return count;
}

// Adds two signed numbers: the byte at +0x1c is the sign.
// HYPOTHESIS: not exact in the last call only: the original writes `b` and `a` back to their own
// argument slots and jumps to 0x006eb9b0; this build pushes the three arguments, calls and returns.
// FUNCTION: STARFLEETOP 0x006eb610
void fn_006eb610( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b )
{
	fn_006eaa00_object* to = (fn_006eaa00_object*)&result;
	const fn_006eaa00_object* left = (const fn_006eaa00_object*)&a;
	const fn_006eaa00_object* right = (const fn_006eaa00_object*)&b;
	if( left->m_1a == 0 )
	{
		fn_006eacf0( to, right );
		return;
	}
	if( right->m_1a == 0 )
	{
		fn_006eacf0( to, left );
		return;
	}
	if( left->m_1c )
	{
		if( right->m_1c )
		{
			fn_006eb9b0( result, a, b );
			to->m_1c = 1;
		}
		else
			fn_006eba20( result, b, a, true );
	}
	else if( right->m_1c )
		fn_006eba20( result, a, b, true );
	else
		fn_006eb9b0( result, a, b );
}

// Compares two signed numbers: 1, -1 or 0.
// HYPOTHESIS: not exact in the two calls of 0x006eb7a0 only: the original writes the arguments to
// its own argument slots and jumps; this build pushes them, calls and returns.
// FUNCTION: STARFLEETOP 0x006eb750
int fn_006eb750( const fn_006eaa00_object* a, const fn_006eaa00_object* b )
{
	if( a->m_1a == 0 && b->m_1a == 0 )
		return 0;
	if( a->m_1c )
	{
		if( b->m_1c )
			return fn_006eb7a0( b, a );
		return -1;
	}
	if( b->m_1c )
		return 1;
	return fn_006eb7a0( a, b );
}

// Compares two numbers without their signs.
// FUNCTION: STARFLEETOP 0x006eb7a0
int fn_006eb7a0( const fn_006eaa00_object* a, const fn_006eaa00_object* b )
{
	return fn_006eb310( a->m_14, b->m_14, a->m_1a, b->m_1a );
}

// Adds two numbers without their signs: the sum is positive.
// FUNCTION: STARFLEETOP 0x006eb9b0
void fn_006eb9b0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b )
{
	fn_006eaa00_object* to = (fn_006eaa00_object*)&result;
	const fn_006eaa00_object* left = (const fn_006eaa00_object*)&a;
	const fn_006eaa00_object* right = (const fn_006eaa00_object*)&b;
	if( left->m_1a < right->m_1a )
	{
		fn_006eb9b0( result, b, a );
		return;
	}
	int countA = left->m_1a;
	int countB = right->m_1a;
	fn_006ead20( to, countA + 1, true );
	to->m_1c = 0;
	to->m_1a = fn_006eb080( to->m_14, left->m_14, right->m_14, countA, countB );
}
