// Unit:      unsorted/fn_00619000.cpp
// Functions: 0x00619010 to 0x00619bc0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <stdio.h>
#include <exception>
#include <vector>

#include "unsorted/fn_00618f70_owner.h"

// Lists the serial ports that can be opened, COM1 to COM4.
// FUNCTION: STARFLEETOP 0x00619080
void fn_00618f70_owner::fn_00619080()
{
	m_70.clear();
	for ( int i = 1; i < 5; i++ )
	{
		char name[12];
		sprintf( name, "COM%d", i );
		HANDLE port = CreateFile( name, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0 );
		if ( port != INVALID_HANDLE_VALUE )
		{
			CloseHandle( port );
			fn_00619a00_owner entry;
			entry.m00.f0.fn_0060f810( name );
			entry.m0c = i;
			m_70.push_back( entry );
		}
	}
}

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
#include "unsorted/fn_00619a00_owner.h"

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







// FUNCTION: STARFLEETOP 0x00619a50
fn_00619af0_owner::fn_00619af0_owner( const char* pName, const fn_00619a20_Context& context )
	: exception( pName ), fn_00619a20_Context( context )
{
	if ( context.fD )
	{
		OutputDebugString( pName );
		OutputDebugString( "\n" );
	}
}

// FUNCTION: STARFLEETOP 0x00619ab0
fn_00619af0_owner::fn_00619af0_owner( const fn_00619af0_owner& other )
	: exception( other )
{
	// MATCH-ONLY: through the first field; a conversion to the base adds a null test.
	fn_00619a20_Context::operator=( *(const fn_00619a20_Context*)&other.fA );
}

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
