// Unit:      unsorted/fn_006EC000.cpp
// Functions: 0x006ec1c0 to 0x006ecf80, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor has its body in the exception's header
#define XSTRING_FN_005DA180	// MATCH-ONLY: _Grow by its claimed name, for the byte string below
#include <exception>
#include <memory>
#include <string>
#include "unsorted/fn_006eaa30_string.h"
#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#include "unsorted/WONAPI__BigInteger.h"

#include "unsorted/WONAPI__ArithmeticException.h"
// The class is in the header above; empty lines keep the line numbers.
#include "unsorted/fn_006eaa00_object.h"









// HYPOTHESIS: none of these is written yet; the parameters are what the calls below pass.
// 0x006eaa00 counts the bits, 0x006eacf0 copies, 0x006eb040 sets zero, 0x006eb060 sets one,
// 0x006eb750 compares, 0x006eb7d0 and 0x006eb8d0 shift left and right.
int fn_006eaa00( const WONAPI::BigInteger& a );
void fn_006eacf0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a );
void fn_006eb040( WONAPI::BigInteger& result );
void fn_006eb060( WONAPI::BigInteger& result );
void fn_006eb610( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eb6a0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
int fn_006eb750( const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eb7d0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, int count );
void fn_006eb8d0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, int count );
// HYPOTHESIS: multiplies a by b.
void fn_006ebad0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
// HYPOTHESIS: multiplies a by b; 0x006ec800 only passes the last parameter on, so its type is open.
void fn_006ebde0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, int param4 );

// Divides a by b; either result may be left out.
// HYPOTHESIS: the original has no null test before it deletes the quotient (it has one for the
// remainder); this has both, 4 bytes more. The rest is the same.
// FUNCTION: STARFLEETOP 0x006ec1c0
void fn_006ec1c0( WONAPI::BigInteger* pQuotient, WONAPI::BigInteger* pRemainder, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b )
{
	if (b.field_1a == 0)
		throw WONAPI::ArithmeticException( "div: Divide by zero" );

	if (fn_006eb750( a, b ) < 0)
	{
		if (pRemainder)
			fn_006eacf0( *pRemainder, a );
		if (pQuotient)
			fn_006eb040( *pQuotient );
		return;
	}

	WONAPI::BigInteger* q = pQuotient;
	WONAPI::BigInteger* r = pRemainder;
	if (!pQuotient)
		q = new WONAPI::BigInteger;
	if (!pRemainder)
		r = new WONAPI::BigInteger;

	std::auto_ptr<WONAPI::BigInteger> quotientOwner( q );
	std::auto_ptr<WONAPI::BigInteger> remainderOwner( r );
	if (pQuotient)
		quotientOwner.release();
	if (pRemainder)
		remainderOwner.release();

	WONAPI::BigInteger divisor;
	fn_006eacf0( *r, a );
	fn_006eb040( *q );
	int shift = fn_006eaa00( a ) - fn_006eaa00( b );
	fn_006eb7d0( divisor, b, shift );
	for (; shift >= 0; shift--)
	{
		if (q->field_1a == 0)
		{
			if (fn_006eb750( *r, divisor ) >= 0)
			{
				fn_006eb060( *q );
				fn_006eb6a0( *r, *r, divisor );
			}
		}
		else
		{
			fn_006eb7d0( *q, *q, 1 );
			if (fn_006eb750( *r, divisor ) >= 0)
			{
				q->field_14[0] |= 1;
				fn_006eb6a0( *r, *r, divisor );
			}
		}
		fn_006eb8d0( divisor, divisor, 1 );
	}
	q->field_1c = a.field_1c ^ b.field_1c;
}

int fn_006eaa00( const fn_006eaa00_object* number );
bool fn_006eab50( const fn_006eaa00_object* number, int bit );
void fn_006eb060( fn_006eaa00_object* number );
void fn_006ebff0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006ec800( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits, int param7 );
void fn_006eca40( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& modulus );

// Raises a to the power of exponent modulo modulus, by repeated squaring; a negative exponent gives
// the inverse. The reciprocal and its count are the ones 0x006ec5f0 gives.
// FUNCTION: STARFLEETOP 0x006ec4c0
void fn_006ec4c0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& exponent, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits )
{
	WONAPI::BigInteger power;
	fn_006ebff0( power, a, modulus );
	int count = fn_006eaa00( (const fn_006eaa00_object*)&exponent );
	if (exponent.field_14[0] & 1)
		fn_006ebff0( result, a, modulus );
	else
		fn_006eb060( (fn_006eaa00_object*)&result );

	unsigned long* work = new unsigned long[modulus.field_1a * 6];
	for (int i = 1; i < count; i++)
	{
		fn_006ec800( power, power, power, modulus, reciprocal, bits, (int)work );
		if (fn_006eab50( (const fn_006eaa00_object*)&exponent, i ))
			fn_006ec800( result, result, power, modulus, reciprocal, bits, (int)work );
	}
	delete[] work;

	if (exponent.field_1c)
		fn_006eca40( result, result, modulus );
}

// The reciprocal 0x006ec800 multiplies by: 2 to the power of twice a's bit count, divided by a.
// FUNCTION: STARFLEETOP 0x006ec5f0
int fn_006ec5f0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a )
{
	WONAPI::BigInteger power;
	fn_006eb060( power );
	int bits = fn_006eaa00( a );
	fn_006eb7d0( power, power, bits * 2 );
	fn_006ec1c0( &result, 0, power, a );
	return bits + 1;
}

// The greatest common divisor of a and b, by halving and subtracting.
// FUNCTION: STARFLEETOP 0x006ec680
void fn_006ec680( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b )
{
	WONAPI::BigInteger first;
	WONAPI::BigInteger second;
	fn_006eacf0( first, a );
	fn_006eacf0( second, b );

	WONAPI::BigInteger* u = &first;
	WONAPI::BigInteger* v = &second;
	int shift = 0;
	while (v->field_1a != 0)
	{
		if (u->field_14[0] & 1)
		{
			if (v->field_14[0] & 1)
			{
				fn_006eb6a0( *u, *u, *v );
				fn_006eb8d0( *u, *u, 1 );
				if (fn_006eb750( *u, *v ) < 0)
				{
					WONAPI::BigInteger* swap = u;
					u = v;
					v = swap;
				}
			}
			else
			{
				fn_006eb8d0( *v, *v, 1 );
				if (fn_006eb750( *u, *v ) < 0)
				{
					WONAPI::BigInteger* swap = u;
					u = v;
					v = swap;
				}
			}
		}
		else if (v->field_14[0] & 1)
		{
			fn_006eb8d0( *u, *u, 1 );
			if (fn_006eb750( *u, *v ) < 0)
			{
				WONAPI::BigInteger* swap = u;
				u = v;
				v = swap;
			}
		}
		else
		{
			fn_006eb8d0( *u, *u, 1 );
			fn_006eb8d0( *v, *v, 1 );
			shift++;
		}
	}

	if (shift > 0)
		fn_006eb7d0( result, *u, shift );
	else
		fn_006eacf0( result, *u );
}

// FUNCTION: STARFLEETOP 0x006ec7c0
void fn_006ec7c0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b )
{
	if (fn_006eb750( a, b ) > 0)
		fn_006ec680( result, a, b );
	else
		fn_006ec680( result, b, a );
}

// Multiplies a by b modulo modulus, with the reciprocal and the count that 0x006ec5f0 gives.
// FUNCTION: STARFLEETOP 0x006ec800
void fn_006ec800( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b, const WONAPI::BigInteger& modulus, const WONAPI::BigInteger& reciprocal, short bits, int param7 )
{
	WONAPI::BigInteger product;
	WONAPI::BigInteger temp;
	WONAPI::BigInteger quotient;
	WONAPI::BigInteger high;
	fn_006ebde0( product, a, b, param7 );
	fn_006eb8d0( high, product, bits - 1 );
	fn_006ebde0( temp, high, reciprocal, param7 );
	fn_006eb8d0( quotient, temp, bits - 1 );
	fn_006ebde0( temp, modulus, quotient, param7 );
	fn_006eb6a0( result, product, temp );

	int count = 0;
	while (fn_006eb750( result, modulus ) >= 0)
	{
		if (count++ > 2)
			throw WONAPI::ArithmeticException( "modMulRecip" );
		fn_006eb6a0( result, result, modulus );
	}
}

// The inverse of a modulo modulus, by the extended Euclidean algorithm.
// FUNCTION: STARFLEETOP 0x006eca40
void fn_006eca40( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& modulus )
{
	if (a.field_1c || modulus.field_1c)
		throw WONAPI::ArithmeticException( "inverseModN" );

	WONAPI::BigInteger first1;
	WONAPI::BigInteger first2;
	WONAPI::BigInteger first3;
	fn_006eacf0( first3, a );
	WONAPI::BigInteger second1;
	WONAPI::BigInteger second2;
	WONAPI::BigInteger second3;
	fn_006eacf0( second3, modulus );

	WONAPI::BigInteger* u1 = &first1;
	WONAPI::BigInteger* u2 = &first2;
	WONAPI::BigInteger* u3 = &first3;
	WONAPI::BigInteger* v1 = &second1;
	WONAPI::BigInteger* v2 = &second2;
	WONAPI::BigInteger* v3 = &second3;
	fn_006eb060( *u1 );
	fn_006eb060( *v2 );
	fn_006eb040( *u2 );
	fn_006eb040( *v1 );

	WONAPI::BigInteger third1;
	WONAPI::BigInteger third2;
	WONAPI::BigInteger third3;
	WONAPI::BigInteger quotient;
	WONAPI::BigInteger product;
	WONAPI::BigInteger* t1 = &third1;
	WONAPI::BigInteger* t2 = &third2;
	WONAPI::BigInteger* t3 = &third3;
	while (v3->field_1a != 0)
	{
		fn_006ec1c0( &quotient, t3, *u3, *v3 );
		fn_006ebad0( *t1, quotient, *v2 );
		fn_006eb6a0( *t2, *u2, *t1 );
		fn_006ebad0( product, quotient, *v1 );
		fn_006eb6a0( *t1, *u1, product );

		WONAPI::BigInteger* swap1 = u1;
		WONAPI::BigInteger* swap2 = u2;
		WONAPI::BigInteger* swap3 = u3;
		u1 = v1;
		u2 = v2;
		u3 = v3;
		v1 = t1;
		v2 = t2;
		v3 = t3;
		t1 = swap1;
		t2 = swap2;
		t3 = swap3;
	}

	if (u1->field_1c)
		fn_006eb610( *u1, *u1, modulus );
	fn_006eacf0( result, *u1 );
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global at 0x00c7f388; its name is not known.
// FUNCTION: STARFLEETOP 0x006ece30
WONAPI::BigInteger g_00c7f388 = 0;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006ece50 is not defined in a unit yet.
void fn_006ece50();

// FUNCTION: STARFLEETOP 0x006ece40
void fn_006ece40()
{
	atexit(fn_006ece50);
}

// HYPOTHESIS: a global at 0x00c7f368; its name is not known.
// FUNCTION: STARFLEETOP 0x006ece80
WONAPI::BigInteger g_00c7f368 = 1;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006ecea0 is not defined in a unit yet.
void fn_006ecea0();

// FUNCTION: STARFLEETOP 0x006ece90
void fn_006ece90()
{
	atexit(fn_006ecea0);
}

// FUNCTION: STARFLEETOP 0x006ecec0
WONAPI::BigInteger::BigInteger()
{
	((fn_006eaa00_object*)this)->fn_006eac90();
}

// The copy below is written on the number's other view.
void fn_006eacf0( fn_006eaa00_object* to, const fn_006eaa00_object* from );

// FUNCTION: STARFLEETOP 0x006ecee0
WONAPI::BigInteger::BigInteger( const BigInteger& other )
{
	((fn_006eaa00_object*)this)->fn_006eac90();
	fn_006eacf0( (fn_006eaa00_object*)this, (const fn_006eaa00_object*)&other );
}

// FUNCTION: STARFLEETOP 0x006ecf10
WONAPI::BigInteger::BigInteger( int value )
{
	((fn_006eaa00_object*)this)->fn_006eac90();
	field_1c = value < 0;
	if (field_1c)
		field_14[0] = -value;
	else
		field_14[0] = value;
	field_1a = 1;
	if (value == 0)
		field_1a = 0;
}

// FUNCTION: STARFLEETOP 0x006ecf60
WONAPI::BigInteger::BigInteger( const fn_006eaa30_string& bytes )
{
	((fn_006eaa00_object*)this)->fn_006eac90();
	((fn_006eaa00_object*)this)->fn_006eaf60( bytes );
}

class fn_006f1d30_object;
fn_006eaa30_string fn_006eaa30( int bits, fn_006f1d30_object* source );

// HYPOTHESIS: the source of the bytes is one class under two names; the cast gives 0x006eaa30 the
// one it is claimed with.
// FUNCTION: STARFLEETOP 0x006ecf80
WONAPI::BigInteger::BigInteger( int bits, fn_006f1ae0_object& source )
{
	((fn_006eaa00_object*)this)->fn_006eac90();
	((fn_006eaa00_object*)this)->fn_006eaf60( fn_006eaa30( bits, (fn_006f1d30_object*)&source ) );
}
