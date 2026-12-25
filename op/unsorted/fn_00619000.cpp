// Unit:      unsorted/fn_00619000.cpp
// Functions: 0x00619010 to 0x00619bc0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <exception>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00619190_owner
{
public:
	int * fn_00619190();

	char	pad00[0x70];
	int	m_70;
};

// FUNCTION: STARFLEETOP 0x00619190
int * fn_00619190_owner::fn_00619190()
{
	return &m_70;
}

// HYPOTHESIS: 0x0060f790 is Integer::operator= (library lead); only its 12-byte size is known.
#include "unsorted/Integer.h"
// The class is in the header above; empty lines keep the line numbers.









// HYPOTHESIS: an unnamed class holding an Integer and a flag; 0x00619a00 is its assignment.
class fn_00619a00_owner
{
public:
	fn_00619a00_owner &operator=( const fn_00619a00_owner &other );

	CryptoPP::Integer	m00;
	bool	m0c;
};

// FUNCTION: STARFLEETOP 0x00619a00
fn_00619a00_owner &fn_00619a00_owner::operator=( const fn_00619a00_owner &other )
{
	m00 = other.m00;
	m0c = other.m0c;
	return *this;
}

// HYPOTHESIS: the context argument of the thrown types; declared in unsorted/fn_00616000.cpp.
class fn_00619a20_Context;

#include "unsorted/fn_00619af0_owner.h"
// The class is in the header above; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x00619af0
fn_00619af0_owner::~fn_00619af0_owner()
{
}

#include "unsorted/fn_00616000_Error.h"

// FUNCTION: STARFLEETOP 0x00619b10
fn_00616000_Error::fn_00616000_Error( const char* pName, const fn_00619a20_Context& context )
	: fn_00619af0_owner( pName, context )
{
}

// HYPOTHESIS: a sibling error class with vtable 0x007b6618; its thrower is unknown.
class fn_00619b30_Error : public fn_00619af0_owner
{
public:
	fn_00619b30_Error( const char* pName, const fn_00619a20_Context& context );
};

// FUNCTION: STARFLEETOP 0x00619b30
fn_00619b30_Error::fn_00619b30_Error( const char* pName, const fn_00619a20_Context& context )
	: fn_00619af0_owner( pName, context )
{
}

// HYPOTHESIS: an error class derived from fn_00619b30_Error, vtable 0x007b660c, with no name in the exe.
class fn_00619b50_Error : public fn_00619b30_Error
{
public:
	fn_00619b50_Error( const char* pName, const fn_00619a20_Context& context );
};

// FUNCTION: STARFLEETOP 0x00619b50
fn_00619b50_Error::fn_00619b50_Error( const char* pName, const fn_00619a20_Context& context )
	: fn_00619b30_Error( pName, context )
{
}
