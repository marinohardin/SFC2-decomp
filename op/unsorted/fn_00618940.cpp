// Unit:      unsorted/fn_00618940.cpp
// Functions: 0x00618940 to 0x00618ff0, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <string.h>
#include <vector>

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00618850_owner.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: the kinds of data an address element holds; the values are DirectPlay's.
extern const GUID g_007bb068;	// the port
extern const GUID g_007bb078;	// the internet address
extern const GUID g_007bb0a8;	// the service provider
// HYPOTHESIS: DirectPlay's service providers for TCP/IP and IPX.
extern const GUID g_007bb0f8;
extern const GUID g_007bb108;

// HYPOTHESIS: one element of a compound address; its size and fields fit DirectPlay's.
struct fn_00618990_Element
{
	GUID f0;
	unsigned long f10;
	const void* f14;
};

// HYPOTHESIS: three kinds of 0x00618850's class (vftables 0x007b6630, 0x007b6634, 0x007b663c),
// told apart by the number each gives its base; their names are not known.
class fn_00618950_owner : public fn_00618850_owner
{
public:
	fn_00618950_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00618990( const char* pAddress, unsigned short port );

	unsigned char m_24;	// HYPOTHESIS: the number of elements in use
	fn_00618990_Element m_28[3];
	const char* m_70;
	unsigned short m_74;
};

class fn_00618af0_owner : public fn_00618850_owner
{
public:
	fn_00618af0_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00618b40();

	unsigned char m_24;	// HYPOTHESIS: the number of elements in use
	fn_00618990_Element m_28[3];
};

class fn_00618f70_owner : public fn_00618850_owner
{
public:
	fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00619080();

	char fPad[0x4c];
	std::vector< c_004329af_entry > m_70;
};

// FUNCTION: STARFLEETOP 0x00618950
fn_00618950_owner::fn_00618950_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 1 )
{
}

// Lists the parts of a TCP/IP address: the provider, the host and, unless it is 0, the port.
// HYPOTHESIS: the class is that of the constructor before it.
// FUNCTION: STARFLEETOP 0x00618990
void fn_00618950_owner::fn_00618990( const char* pAddress, unsigned short port )
{
	m_70 = pAddress;
	m_74 = port;
	m_24 = 0;

	m_28[m_24].f0 = g_007bb0a8;
	m_28[m_24].f10 = sizeof( GUID );
	m_28[m_24].f14 = &g_007bb0f8;
	m_24++;

	m_28[m_24].f0 = g_007bb078;
	m_28[m_24].f10 = strlen( m_70 ) + 1;
	m_28[m_24].f14 = m_70;
	m_24++;

	if ( port != 0 )
	{
		m_28[m_24].f0 = g_007bb068;
		m_28[m_24].f10 = sizeof( m_74 );
		m_28[m_24].f14 = &m_74;
		m_24++;
	}

	if ( m_24 > 3 )
		throw fn_00616000_Error( "Too many address elements", fn_00619a20_Context() );
	m_18 = 0;
}

// FUNCTION: STARFLEETOP 0x00618af0
fn_00618af0_owner::fn_00618af0_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 2 )
{
}

// Lists the one part of an IPX address, the provider.
// HYPOTHESIS: the class is that of the constructor before it.
// FUNCTION: STARFLEETOP 0x00618b40
void fn_00618af0_owner::fn_00618b40()
{
	m_24 = 0;

	m_28[m_24].f0 = g_007bb0a8;
	m_28[m_24].f10 = sizeof( GUID );
	m_28[m_24].f14 = &g_007bb108;
	m_24++;

	if ( m_24 > 3 )
		throw fn_00616000_Error( "Too many address elements", fn_00619a20_Context() );
	m_18 = 0;
}

// HYPOTHESIS: a global at 0x00c3b638 built from the empty string.
// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x00618d20
fn_0060f640_str g_00c3b638 = "";

// FUNCTION: STARFLEETOP 0x00618f70
fn_00618f70_owner::fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 4 )
{
	fn_00619080();
}
