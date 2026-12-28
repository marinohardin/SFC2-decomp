// Unit:      unsorted/fn_006EB000.cpp
// Functions: 0x006eb040 to 0x006ebff0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign( string, pos, n ) is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor has its body in the exception's header
#include <exception>
#include <string>
#include "unsorted/fn_006eaa00_object.h"

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#include "unsorted/WONAPI__BigInteger.h"

#include "unsorted/WONAPI__ArithmeticException.h"
// The class is in the header above; empty lines keep the line numbers.












void fn_006eacf0( fn_006eaa00_object* to, const fn_006eaa00_object* from );
void fn_006ead20( fn_006eaa00_object* number, int size, bool keep );
void fn_006eb200( unsigned long* to, const unsigned long* a, const unsigned long* b, int countA, int countB );
// HYPOTHESIS: what the parameters mean, from the call in 0x006ebde0: `work` has room for three times
// `count` words, and `count` is the longer number's word count.
void fn_006eb380( unsigned long* to, unsigned long* work, const unsigned long* a, const unsigned long* b, int count, int countA, int countB );
int fn_006eaa00( const fn_006eaa00_object* number );
void fn_006eabe0( unsigned long* to, const unsigned long* from, unsigned int count );
void fn_006eb040( fn_006eaa00_object* number );
int fn_006eb7a0( const fn_006eaa00_object* a, const fn_006eaa00_object* b );
void fn_006eb9b0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
// HYPOTHESIS: the last parameter's type; its callers here pass 1.
void fn_006eba20( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, bool sign );

// Sets the number to zero.
// FUNCTION: STARFLEETOP 0x006eb040
void fn_006eb040( fn_006eaa00_object* number )
{
	number->m_14[0] = 0;
	number->m_1c = 0;
	number->m_1a = 0;
}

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

// Multiplies two numbers word by word; the result has the words of both.
// FUNCTION: STARFLEETOP 0x006eb200
void fn_006eb200( unsigned long* to, const unsigned long* a, const unsigned long* b, int countA, int countB )
{
	memset( to, 0, ( countA + countB ) * sizeof( unsigned long ) );
	for( int i = 0; i < countA; i++ )
	{
		unsigned long carry = 0;
		int k = i;
		unsigned __int64 factor = a[i];
		for( int j = 0; j < countB; k++, j++ )
		{
			unsigned __int64 value = b[j] * factor + carry + to[k];
			to[k] = (unsigned long)value;
			carry = (unsigned long)( value >> 32 );
		}
		to[k] = carry;
	}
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

// Multiplies two numbers of `count` words by halves (Karatsuba): three products of half the length
// instead of four. An odd last word is multiplied separately.
// FUNCTION: STARFLEETOP 0x006eb380
void fn_006eb380( unsigned long* to, unsigned long* work, const unsigned long* a, const unsigned long* b, int count, int countA, int countB )
{
	if( count <= 16 )
	{
		fn_006eb200( to, a, b, count, count );
		return;
	}
	int half = count >> 1;
	int total = count * 2;
	const unsigned long* highA = a + half;
	const unsigned long* highB = b + half;
	unsigned long* upper = to + half * 2;
	unsigned long* rest = work + count;
	if( countB <= half )
	{
		memset( to, 0, total * sizeof( unsigned long ) );
		fn_006eb380( to + half, rest, highA, b, half, half, countB );
		fn_006eb380( work, rest, a, b, half, half, countB );
		fn_006eb080( to, to, work, half + count, count );
	}
	else
	{
		bool negative = false;
		if( fn_006eb310( highA, a, half, half ) > 0 )
			fn_006eb140( to, highA, a, half, half );
		else
		{
			fn_006eb140( to, a, highA, half, half );
			negative = true;
		}
		if( fn_006eb310( highB, b, half, half ) > 0 )
		{
			fn_006eb140( upper, highB, b, half, half );
			negative = !negative;
		}
		else
			fn_006eb140( upper, b, highB, half, half );
		fn_006eb380( work, rest, to, upper, half, half, half );
		fn_006eb380( to, rest, a, b, half, half, half );
		fn_006eb380( upper, rest, highA, highB, half, half, half );
		int used = fn_006eb080( rest, to, upper, half * 2, half * 2 );
		if( negative )
			fn_006eb140( rest, rest, work, used, half * 2 );
		else
			used = fn_006eb080( rest, rest, work, used, half * 2 );
		fn_006eb080( to + half, to + half, rest, half + count, used );
	}
	if( count & 1 )
	{
		if( b[count - 1] != 0 )
		{
			fn_006eb2b0( work, a, b[count - 1], count - 1 );
			fn_006eb080( to + count - 1, to + count - 1, work, count, count );
		}
		fn_006eb2b0( rest, b, a[count - 1], count - 1 );
		fn_006eb080( to + count - 1, to + count - 1, rest, count, count );
		unsigned __int64 value = a[count - 1] * b[count - 1] + to[total - 2];
		to[total - 2] = (unsigned long)value;
		to[total - 1] = (unsigned long)( value >> 32 );
	}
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

// Subtracts two signed numbers: the byte at +0x1c is the sign.
// FUNCTION: STARFLEETOP 0x006eb6a0
void fn_006eb6a0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b )
{
	fn_006eaa00_object* to = (fn_006eaa00_object*)&result;
	const fn_006eaa00_object* left = (const fn_006eaa00_object*)&a;
	const fn_006eaa00_object* right = (const fn_006eaa00_object*)&b;
	if( left->m_1a == 0 )
	{
		fn_006eacf0( to, right );
		if( right->m_1a > 0 )
			to->m_1c = right->m_1c ^ 1;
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
			fn_006eba20( result, b, a, true );
		else
		{
			fn_006eb9b0( result, b, a );
			to->m_1c = 1;
		}
	}
	else if( right->m_1c )
		fn_006eb9b0( result, a, b );
	else
		fn_006eba20( result, a, b, true );
}

// Compares two signed numbers: 1, -1 or 0.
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

// Shifts a number left by `shift` bits.
// HYPOTHESIS: not exact: the original reads m_14 once, before the copy, and still indexes it by `i`
// in both loops; this build reads it again in each step (with a local pointer it steps the pointer
// instead) and needs one stack slot more, so its registers differ.
// FUNCTION: STARFLEETOP 0x006eb7d0
void fn_006eb7d0( fn_006eaa00_object* to, const fn_006eaa00_object* from, int shift )
{
	if( from->m_1a == 0 )
	{
		fn_006eb040( to );
		return;
	}
	int bits = shift % 32;
	int words = shift / 32;
	int count = from->m_1a;
	fn_006ead20( to, count + words, true );
	to->m_1a = count + words;
	fn_006eabe0( to->m_14 + words, from->m_14, count );
	int i;
	if( words > 0 )
	{
		for( i = words - 1; i >= 0; i-- )
			to->m_14[i] = 0;
	}
	if( bits != 0 )
	{
		unsigned long carry = 0;
		int used = to->m_1a;
		for( i = words; i < used; i++ )
		{
			unsigned long value = to->m_14[i];
			to->m_14[i] = ( value << bits ) | carry;
			carry = value >> ( 32 - bits );
		}
		if( carry != 0 )
		{
			used++;
			fn_006ead20( to, used, true );
			to->m_14[used - 1] = carry;
			to->m_1a = used;
		}
	}
}

// Shifts a number right by `shift` bits.
// FUNCTION: STARFLEETOP 0x006eb8d0
void fn_006eb8d0( fn_006eaa00_object* to, const fn_006eaa00_object* from, int shift )
{
	int bits = shift % 32;
	int words = shift / 32;
	if( words >= from->m_1a )
	{
		fn_006eb040( to );
		return;
	}
	fn_006ead20( to, from->m_1a - words, true );
	to->m_1a = from->m_1a - words;
	fn_006eabe0( to->m_14, from->m_14 + words, to->m_1a );
	if( bits != 0 )
	{
		unsigned long* data = to->m_14;
		int used = to->m_1a;
		unsigned long carry = 0;
		for( int i = used - 1; i > 0; i-- )
		{
			unsigned long value = data[i];
			data[i] = ( value >> bits ) | carry;
			carry = value << ( 32 - bits );
		}
		data[0] = ( data[0] >> bits ) | carry;
		if( used > 0 && data[used - 1] == 0 )
			to->m_1a--;
	}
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

// Subtracts two numbers without their signs, the smaller from the larger. With `sign` set the
// result's sign is stored too: 1 when `b` is the larger.
// FUNCTION: STARFLEETOP 0x006eba20
void fn_006eba20( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, bool sign )
{
	fn_006eaa00_object* to = (fn_006eaa00_object*)&result;
	const fn_006eaa00_object* left = (const fn_006eaa00_object*)&a;
	const fn_006eaa00_object* right = (const fn_006eaa00_object*)&b;
	int order = fn_006eb7a0( left, right );
	if( order == -1 )
	{
		if( sign )
			to->m_1c = 1;
		fn_006eba20( result, b, a, false );
		return;
	}
	if( order != 0 )
	{
		if( order == 1 && sign )
			to->m_1c = 0;
		fn_006ead20( to, left->m_1a, true );
		fn_006eb140( to->m_14, left->m_14, right->m_14, left->m_1a, right->m_1a );
		to->m_1a = fn_006eb5f0( to->m_14, left->m_1a );
	}
	else
		fn_006eb040( to );
}

// Multiplies two signed numbers. The result may not be one of the two.
// FUNCTION: STARFLEETOP 0x006ebad0
void fn_006ebad0( fn_006eaa00_object* to, const fn_006eaa00_object* left, const fn_006eaa00_object* right )
{
	if( to == left || to == right )
		throw WONAPI::ArithmeticException( std::string( "Result must not be either Parameter (a or b)" ) );
	if( left->m_1a == 0 || right->m_1a == 0 )
	{
		fn_006eb040( to );
		return;
	}
	to->m_1c = left->m_1c ^ right->m_1c;
	fn_006ead20( to, right->m_1a + left->m_1a, false );
	to->m_1a = right->m_1a + left->m_1a;
	fn_006eb200( to->m_14, left->m_14, right->m_14, left->m_1a, right->m_1a );
	to->m_1a = fn_006eb5f0( to->m_14, to->m_1a );
}

// The compiler's own copy constructor, for the throw in 0x006ebad0.
// HYPOTHESIS: not exact in registers only: the original keeps `this` in ebp and reads it back into
// eax for the vftable, this build uses edi for both. Tried without effect: the constructor written
// out, inline or not; a destructor of its own; the string's _Grow and _Freeze without their bodies.
// FUNCTION: STARFLEETOP 0x006ebc80 ??0ArithmeticException@WONAPI@@QAE@ABV01@@Z

// Multiplies two signed numbers through 0x006eb380, which needs working room: `buffer`, or its own
// where that is 0. The result may not be one of the two.
// FUNCTION: STARFLEETOP 0x006ebde0
void fn_006ebde0( fn_006eaa00_object* to, fn_006eaa00_object* left, fn_006eaa00_object* right, unsigned long* buffer )
{
	unsigned long* work = buffer;
	if( to == left || to == right )
		throw WONAPI::ArithmeticException( std::string( "Result must not be either Parameter (a or b)" ) );
	if( left->m_1a == 0 || right->m_1a == 0 )
	{
		fn_006ebad0( to, left, right );
		return;
	}
	if( left->m_1a < right->m_1a )
	{
		fn_006ebde0( to, right, left, buffer );
		// MATCH-ONLY: a store that emits nothing, for 0x006ebde0: without a statement after the call
		// VC6 turns it into a loop, and the original really calls itself.
		work = 0;
		return;
	}
	to->m_1c = left->m_1c ^ right->m_1c;
	int count = left->m_1a;
	if( buffer == 0 )
		work = new unsigned long[count * 3];
	fn_006ead20( left, count, true );
	fn_006ead20( right, count, true );
	fn_006ead20( to, count * 2, false );
	to->m_1a = right->m_1a + left->m_1a;
	fn_006eb380( to->m_14, work, left->m_14, right->m_14, left->m_1a, left->m_1a, right->m_1a );
	to->m_1a = fn_006eb5f0( to->m_14, to->m_1a );
	if( buffer == 0 )
		delete[] work;
}

// Leaves the remainder of `m` divided by `n`, by shifting and subtracting; a negative `m` gives `n`
// less the remainder. The result may not be `m`.
// FUNCTION: STARFLEETOP 0x006ebff0
void fn_006ebff0( WONAPI::BigInteger& result, const WONAPI::BigInteger& m, const WONAPI::BigInteger& n )
{
	fn_006eaa00_object* to = (fn_006eaa00_object*)&result;
	const fn_006eaa00_object* left = (const fn_006eaa00_object*)&m;
	const fn_006eaa00_object* right = (const fn_006eaa00_object*)&n;
	if( to == left )
		throw WONAPI::ArithmeticException( std::string( "Result must not be the same object as m" ) );
	fn_006eacf0( to, left );
	if( fn_006eb7a0( left, right ) < 0 )
	{
		if( left->m_1c )
		{
			to->m_1c = 1;
			fn_006eb610( result, n, result );
		}
		return;
	}
	to->m_1c = 0;
	int shift = fn_006eaa00( left ) - fn_006eaa00( right );
	WONAPI::BigInteger divisor;
	fn_006eb7d0( (fn_006eaa00_object*)&divisor, right, shift );
	for( int i = shift; i >= 0; i-- )
	{
		if( fn_006eb750( to, (fn_006eaa00_object*)&divisor ) >= 0 )
			fn_006eb6a0( result, result, divisor );
		fn_006eb8d0( (fn_006eaa00_object*)&divisor, (fn_006eaa00_object*)&divisor, 1 );
	}
	if( left->m_1c )
	{
		to->m_1c = 1;
		fn_006eb610( result, n, result );
	}
}
