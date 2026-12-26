// Unit:      unsorted/fn_00611000.cpp
// Functions: 0x006111e0 to 0x00611f90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00619af0_owner.h"

// HYPOTHESIS: an error class with vtable 0x007b6600 and no name in the exe. Its bases are a class
// with vtable 0x007b660c, whose 0x10 bytes after exception fn_00619af0_owner's copy constructor
// copies, and a long at +0x1c.
class fn_00611530_base : public fn_00619af0_owner
{
public:
	fn_00611530_base( const fn_00611530_base& other )
		: fn_00619af0_owner( other )
	{
	}

	char	m0c[0x10];
};

// MATCH-ONLY: the long sits in a class of its own with an implicit copy constructor, so that it is
// copied before the derived vtable is stored.
class fn_00611530_result : public fn_00611530_base
{
public:
	long	m1c;
};

class fn_00611530_owner : public fn_00611530_result
{
public:
	fn_00611530_owner( const fn_00611530_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00611530
fn_00611530_owner::fn_00611530_owner( const fn_00611530_owner& other )
	: fn_00611530_result( other )
{
}

// HYPOTHESIS: an error class with vtable 0x007b660c and no name in the exe, derived as 0x006107f0's.
class fn_00611560_owner : public fn_00619af0_owner
{
public:
	fn_00611560_owner( const fn_00611560_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00611560
fn_00611560_owner::fn_00611560_owner( const fn_00611560_owner& other )
	: fn_00619af0_owner( other )
{
}

// HYPOTHESIS: an error class with vtable 0x007b6618 and no name in the exe, derived as 0x006107f0's.
class fn_00611580_owner : public fn_00619af0_owner
{
public:
	fn_00611580_owner( const fn_00611580_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00611580
fn_00611580_owner::fn_00611580_owner( const fn_00611580_owner& other )
	: fn_00619af0_owner( other )
{
}
