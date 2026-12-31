// Unit:      unsorted/fn_00618940.cpp
// Functions: 0x00618940 to 0x00618ff0, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <string.h>
#include <vector>

#include "Common/Database/DatabaseObject.h"
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_00616700_Provider.h"
#include "unsorted/fn_00618850_owner.h"
#include "unsorted/Integer.h"
#include "unsorted/tNetControl.h"
#include "unsorted/g_00c3b638_Owner.h"

// HYPOTHESIS: the kinds of data an address element holds; the values are DirectPlay's.
extern const GUID g_007bb068;	// the port
extern const GUID g_007bb078;	// the internet address
extern const GUID g_007bb088;	// the modem
extern const GUID g_007bb098;	// the phone number
extern const GUID g_007bb0a8;	// the service provider
// HYPOTHESIS: DirectPlay's service providers for the modem, TCP/IP and IPX.
extern const GUID g_007bb0d8;
extern const GUID g_007bb0f8;
extern const GUID g_007bb108;

#include "unsorted/fn_00618990_Element.h"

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

#include "unsorted/fn_00618f70_owner.h"

namespace nDatabase
{
// FUNCTION: STARFLEETOP 0x00618940
const tID& tDatabaseObject::GetID() const
{
	return fID;
}
}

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

// MATCH-ONLY: the library's vector as a specialization that only declares insert (0x00619470): the
// compiler expands the library's in-class body otherwise.
template<> class std::vector< CryptoPP::Integer, std::allocator< CryptoPP::Integer > >
{
public:
	typedef CryptoPP::Integer* iterator;
	typedef unsigned int size_type;

	iterator end() { return ( _Last ); }
	void insert( iterator _P, size_type _M, const CryptoPP::Integer& _X );

protected:
	std::allocator< CryptoPP::Integer > allocator;
	iterator _First, _Last, _End;
};

// FUNCTION: STARFLEETOP 0x00618bd0
fn_00616700_Provider::fn_00616700_Provider( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 3 )
{
}

// The compiler makes the destructor and the deleting one (0x00618c60, not claimed: the symbol table
// has no vftable of this class to check it by).
// FUNCTION: STARFLEETOP 0x00618c80 ??1fn_00616700_Provider@@UAE@XZ

// The static member at 0x00c3b638, built from the empty string.
// FUNCTION: STARFLEETOP 0x00618d40
// FUNCTION: STARFLEETOP 0x00618d30
// FUNCTION: STARFLEETOP 0x00618d20
fn_0060f640_str g_00c3b638_Owner::g_00c3b638 = "";

// Adds a copy of each entry to the provider's own list.
// MATCH-ONLY: the original assigns through 0x0060f790 and inserts through 0x00619470, which the
// casts name.
// FUNCTION: STARFLEETOP 0x00618d60
void fn_00616700_Provider::fn_00618d60( std::vector< c_004329af_entry >* pEntries )
{
	for ( std::vector< c_004329af_entry >::iterator it = pEntries->begin(); it != pEntries->end(); ++it )
	{
		fn_00618d60_Entry entry;
		*(CryptoPP::Integer*)&entry.f0 = *(const CryptoPP::Integer*)&*it;
		std::vector< CryptoPP::Integer >* pList = (std::vector< CryptoPP::Integer >*)&m_70;
		pList->insert( pList->end(), 1, *(const CryptoPP::Integer*)&entry );
	}
}

// Lists the parts of a modem address: the provider, the modem and the phone number.
// MATCH-ONLY: the original assigns the strings through 0x0060f790, which the casts name.
// FUNCTION: STARFLEETOP 0x00618df0
void fn_00616700_Provider::fn_00618df0( fn_0060f640_str& modem, fn_0060f640_str& phone )
{
	*(CryptoPP::Integer*)&m_80 = *(const CryptoPP::Integer*)&modem;
	*(CryptoPP::Integer*)&m_8c = *(const CryptoPP::Integer*)&phone;
	m_24 = 0;

	m_28[m_24].f0 = g_007bb0a8;
	m_28[m_24].f10 = sizeof( GUID );
	m_28[m_24].f14 = &g_007bb0d8;
	m_24++;

	m_28[m_24].f0 = g_007bb088;
	m_28[m_24].f10 = modem.fn_0060f6e0() + 1;
	m_28[m_24].f14 = modem.fn_0060f6d0();
	m_24++;

	m_28[m_24].f0 = g_007bb098;
	m_28[m_24].f10 = phone.fn_0060f6e0() + 1;
	m_28[m_24].f14 = phone.fn_0060f6d0();
	m_24++;

	if ( m_24 > 3 )
		throw fn_00616000_Error( "Too many address elements", fn_00619a20_Context() );
	m_18 = 0;
}

// FUNCTION: STARFLEETOP 0x00618f70
fn_00618f70_owner::fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 4 )
{
	fn_00619080();
}

// The compiler's implicit destructor.
// FUNCTION: STARFLEETOP 0x00619010 ??1fn_00618f70_owner@@UAE@XZ
