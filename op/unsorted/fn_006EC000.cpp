// Unit:      unsorted/fn_006EC000.cpp
// Functions: 0x006ec1c0 to 0x006ecf80, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <exception>
#include <memory>
#include <string>

#include "unsorted/WONAPI__BigInteger.h"

// The exe's type information names the class and its base; slot 1 of its vftable (0x007bb00c) is
// exception's own.
// HYPOTHESIS: 0x1c bytes, from the object 0x006ec1c0 throws.
namespace WONAPI { class ArithmeticException : public exception
{
public:
	// MATCH-ONLY: for 0x006ec1c0: the exe passes the literal -1 where this library header's
	// operator= passes npos.
	ArithmeticException( const std::string& text ) { field_c.assign( text, 0, (size_t)-1 ); }

	std::string field_c;
}; }

// HYPOTHESIS: none of these is written yet; the parameters are what the calls below pass.
// 0x006eaa00 counts the bits, 0x006eacf0 copies, 0x006eb040 sets zero, 0x006eb060 sets one,
// 0x006eb750 compares, 0x006eb7d0 and 0x006eb8d0 shift left and right.
int fn_006eaa00( const WONAPI::BigInteger& a );
void fn_006eacf0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a );
void fn_006eb040( WONAPI::BigInteger& result );
void fn_006eb060( WONAPI::BigInteger& result );
void fn_006eb6a0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
int fn_006eb750( const WONAPI::BigInteger& a, const WONAPI::BigInteger& b );
void fn_006eb7d0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, int count );
void fn_006eb8d0( WONAPI::BigInteger& result, const WONAPI::BigInteger& a, int count );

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

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006ece50 is not defined in a unit yet.
void fn_006ece50();

// FUNCTION: STARFLEETOP 0x006ece40
void fn_006ece40()
{
	atexit(fn_006ece50);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006ecea0 is not defined in a unit yet.
void fn_006ecea0();

// FUNCTION: STARFLEETOP 0x006ece90
void fn_006ece90()
{
	atexit(fn_006ecea0);
}
