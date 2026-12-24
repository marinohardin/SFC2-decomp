// Unit:      unsorted/fn_0067C310.cpp
// Functions: 0x0067c310 to 0x0067cb40, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a record of a string and two dwords with no name in the exe; this is its
// assignment operator.
struct fn_0067c580_Record
{
	tString	m_name;
	long	m_28;
	long	m_2c;

	fn_0067c580_Record& fn_0067c580( const fn_0067c580_Record& x );
};

// HYPOTHESIS: a class with a vftable and four dwords, not identified; this is its assignment
// operator (the vftable pointer is not copied).
struct fn_0067caf0_Object
{
	long	m_04;
	long	m_08;
	long	m_0c;
	long	m_10;

	virtual void vfunction1();
	fn_0067caf0_Object& fn_0067caf0( const fn_0067caf0_Object& x );
};

// FUNCTION: STARFLEETOP 0x0067c580
fn_0067c580_Record& fn_0067c580_Record::fn_0067c580( const fn_0067c580_Record& x )
{
	m_name = x.m_name;
	m_28 = x.m_28;
	m_2c = x.m_2c;
	return *this;
}

// HYPOTHESIS: 0x14-byte elements of a container that is not identified; this is the copy of a
// range into raw storage.
struct fn_0067c740_vector
{
	struct entry
	{
		char	m_pad[0x14];
	};

	entry* fn_0067c740( entry* first, entry* last, entry* dest );
};

// The element copy 0x0067ca90, which the symbol table takes for tGroupCell's constructor; it is
// called as a plain function of two pointers.
void fn_0067ca90( fn_0067c740_vector::entry* dest, fn_0067c740_vector::entry* src );

// FUNCTION: STARFLEETOP 0x0067c740
fn_0067c740_vector::entry* fn_0067c740_vector::fn_0067c740( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_0067ca90( dest, first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x0067caf0
fn_0067caf0_Object& fn_0067caf0_Object::fn_0067caf0( const fn_0067caf0_Object& x )
{
	m_04 = x.m_04;
	m_08 = x.m_08;
	m_0c = x.m_0c;
	m_10 = x.m_10;
	return *this;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0067cb50 is not defined in a unit yet.
void fn_0067cb50();

// FUNCTION: STARFLEETOP 0x0067cb40
void fn_0067cb40()
{
	atexit(fn_0067cb50);
}
