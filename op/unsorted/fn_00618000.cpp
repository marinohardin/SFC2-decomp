// Unit:      unsorted/fn_00618000.cpp
// Functions: 0x006181d0 to 0x00618920, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define fn_00432c88_Object_INLINE_TWIN	// MATCH-ONLY: for 0x006185e0
#include <windows.h>
#include <map>
#include <string.h>

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00617da0_owner.h"
#include "unsorted/fn_00617e60_owner.h"
#include "unsorted/fn_00616700_Entry.h"
#include "unsorted/fn_00618850_owner.h"
#include "unsorted/Integer.h"
#include "unsorted/tNetSessionBase.h"
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00614330_Owner.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: the value kept in 0x006181d0's map: a number and a name.
struct fn_006181d0_Entry
{
	long f0;
	fn_0060f640_str f4;
};

typedef std::map< long, fn_006181d0_Entry* > fn_006181d0_map;

// MATCH-ONLY: the library's iterator step written inline, where op/xtree leaves it out of line:
// 0x006181d0 has it expanded.
template<> inline void fn_006181d0_map::_Imp::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the owner is not known; 0x00615e00 is a member of it that fills the map.
class fn_006181d0_owner
{
public:
	long fn_006181d0( const fn_0060f640_str& name );
	void fn_00615e00( GUID id, int a );
	char fPad[0x94];
	fn_006181d0_map f94;
};

// The number of the entry with this name, or 0.
// FUNCTION: STARFLEETOP 0x006181d0
long fn_006181d0_owner::fn_006181d0( const fn_0060f640_str& name )
{
	long number = 0;
	if ( f94.size() == 0 )
		fn_00615e00( g_007bb028, 0 );
	fn_006181d0_map::iterator it = f94.begin();
	while ( it != f94.end() )
	{
		fn_006181d0_Entry* pEntry = ( *it ).second;
		if ( pEntry->f4.fn_0060f6f0( name ) )
		{
			number = pEntry->f0;
			break;
		}
		++it;
	}
	return number;
}

// HYPOTHESIS: the thread procedure 0x006182b0 starts with its this.
unsigned long __stdcall fn_0061a550( void* pArg );

#include "unsorted/fn_006182b0_owner.h"











// HYPOTHESIS: starts the receive thread, then passes 0 to the object at 0x00c3b62c.
// FUNCTION: STARFLEETOP 0x00618290
void fn_0060f950_Object::fn_00618290()
{
	( (fn_006182b0_owner*)this )->fn_006182b0();
	g_00c3b62c->fn_006143a0( 0 );
}

// FUNCTION: STARFLEETOP 0x006182b0
void fn_006182b0_owner::fn_006182b0()
{
	if ( f15c == 0 )
		f15c = CreateEventA( 0, FALSE, FALSE, 0 );
	if ( f160 == 0 )
		f160 = CreateEventA( 0, FALSE, FALSE, 0 );
	if ( f164 == 0 )
	{
		unsigned long id;
		f164 = CreateThread( 0, 0, fn_0061a550, this, 0, &id );
	}
}

// Lets the thread run to its end, then closes it and the event that stops it.
// FUNCTION: STARFLEETOP 0x00618320
void fn_006182b0_owner::fn_00618320()
{
	if ( f164 != 0 )
	{
		DWORD count = ResumeThread( f164 );
		while ( count > 0 && count != 0xffffffff )
			count = ResumeThread( f164 );
		SetEvent( f160 );
		WaitForSingleObject( f164, INFINITE );
		CloseHandle( f164 );
		f164 = 0;
	}
	if ( f160 != 0 )
	{
		CloseHandle( f160 );
		f160 = 0;
	}
}

extern char g_0087e2a4[];	// HYPOTHESIS: the file's name after the current directory

// A number from the settings file in the current directory, or 0.
// FUNCTION: STARFLEETOP 0x006183a0
int fn_0060f950_Object::fn_006183a0( const char* pSection, const char* pKey )
{
	char path[MAX_PATH];
	if ( GetCurrentDirectoryA( MAX_PATH, path ) )
		strcat( path, g_0087e2a4 );
	return GetPrivateProfileIntA( pSection, pKey, 0, path );
}

// This machine's first address.
// FUNCTION: STARFLEETOP 0x00618420
bool fn_0060f950_Object::fn_00618420( unsigned long* pAddress )
{
	char name[0x104];
	if ( gethostname( name, sizeof( name ) ) == SOCKET_ERROR )
		return false;
	hostent* pHost = gethostbyname( name );
	if ( pHost == 0 )
		return false;
	*pAddress = *(unsigned long*)pHost->h_addr_list[0];
	return true;
}

// The first field of the entry with this number, or 0.
// FUNCTION: STARFLEETOP 0x00618480
long fn_00617da0_owner::fn_00618480( long number ) const
{
	long found = 0;
	for ( fn_00617da0_map::const_iterator it = f80.begin(); it != f80.end(); ++it )
	{
		fn_00617da0_Entry* pEntry = ( *it ).second;
		if ( pEntry != 0 && pEntry->f20 == number )
		{
			found = pEntry->f0;
			break;
		}
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x006184f0
void fn_00617e60_owner::fn_006184f0( fn_00617e60_Block* pBlock )
{
	EnterCriticalSection( &f168 );
	fB0.push_back( pBlock );
	LeaveCriticalSection( &f168 );
}

// Deletes the blocks kept in the list and empties it.
// FUNCTION: STARFLEETOP 0x00618560
void fn_00617e60_owner::fn_00618560()
{
	EnterCriticalSection( &f168 );
	for ( std::list< fn_00617e60_Block* >::iterator it = fB0.begin(); it != fB0.end(); ++it )
		delete *it;
	fB0.clear();
	LeaveCriticalSection( &f168 );
}

// MATCH-ONLY: the original assigns the name through 0x0060f790, which the casts name.
// FUNCTION: STARFLEETOP 0x006185e0
tNetSessionBase::tNetSessionBase( fn_0060f640_str name, GUID id, unsigned long flags, unsigned long maxPlayers,
		unsigned long players, const void* pData, int size )
	: field_10( fn_kInlineTwin )
{
	*(CryptoPP::Integer*)&field_04 = *(const CryptoPP::Integer*)&name;
	field_10.m_0 = id;
	field_20 = flags;
	field_24 = (unsigned short)maxPlayers;
	field_26 = (unsigned short)players;
	memset( field_28, 0, sizeof( field_28 ) );
	field_17C = 0;
	if ( size <= (int)sizeof( field_28 ) )
	{
		memcpy( field_28, pData, size );
		field_17C = (short)size;
	}
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose destructor is empty (0x004bd431); neither
// the global nor its class is identified.
// FUNCTION: STARFLEETOP 0x00618770
void fn_00618770()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00618780
fn_00616700_Entry::fn_00616700_Entry()
	: f18( 0 ), fProvider( 0 ), f20( 0 )
{
}

// MATCH-ONLY: the cast gives the provider the virtual destructor of its base class.
// FUNCTION: STARFLEETOP 0x006187d0
fn_00616700_Entry::~fn_00616700_Entry()
{
	delete (fn_00618850_owner*)fProvider;
}

#include "unsorted/fn_00618830_owner.h"


// FUNCTION: STARFLEETOP 0x00618830
char fn_00618830_owner::fn_00618830()
{
	return m_20;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00618840_owner
{
public:
	void fn_00618840(char a1);

	char	pad00[0x20];
	char	m_20;
};

// FUNCTION: STARFLEETOP 0x00618840
void fn_00618840_owner::fn_00618840(char a1)
{
	m_20 = a1;
}

#include <string.h>

// FUNCTION: STARFLEETOP 0x00618850
fn_00618850_owner::fn_00618850_owner(const fn_00618850_elem * a1, int a2, const void * a3, int a4)
	: m_4(a4), m_8(*a1), m_18(1), m_1c(0)
{
	m_20 = a2;
	if (a3 && a2) {
		m_1c = operator new(a2);
		memcpy(m_1c, a3, a2);
	}
}

// FUNCTION: STARFLEETOP 0x006188f0
fn_00618850_owner::~fn_00618850_owner()
{
	if (m_1c) {
		delete (char *)m_1c;
	}
}

#include "unsorted/fn_00618910_owner.h"
// The class is in the header above; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x00618910
char fn_00618910_owner::fn_00618910()
{
	return m_18;
}

// FUNCTION: STARFLEETOP 0x00618920
unsigned short* tString::fn_00618920()
{
	return fInstanceControl.fMemSpace.begin();
}
