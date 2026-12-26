// Unit:      unsorted/fn_00618000.cpp
// Functions: 0x006181d0 to 0x00618920, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <map>

#include "unsorted/fn_0060f640_str.h"

extern const GUID g_007bb028;	// HYPOTHESIS: the null GUID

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

// HYPOTHESIS: the owner is not known: two events and the thread started with this.
class fn_006182b0_owner
{
public:
	void fn_006182b0();
	char fPad[0x15c];
	HANDLE f15c;
	HANDLE f160;
	HANDLE f164;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00618830_owner
{
public:
	char fn_00618830();

	char	pad00[0x20];
	char	m_20;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence (vftable 0x007b662c).
class fn_00618850_elem
{
public:
	int	m_0;
	int	m_4;
	int	m_8;
	int	m_c;
};

class fn_00618850_owner
{
public:
	fn_00618850_owner(const fn_00618850_elem * a1, int a2, const void * a3, int a4);
	virtual ~fn_00618850_owner();

	int	m_4;
	fn_00618850_elem	m_8;
	char	m_18;
	void *	m_1c;
	int	m_20;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00618910_owner
{
public:
	char fn_00618910();

	char	pad00[0x18];
	char	m_18;
};

// FUNCTION: STARFLEETOP 0x00618910
char fn_00618910_owner::fn_00618910()
{
	return m_18;
}
