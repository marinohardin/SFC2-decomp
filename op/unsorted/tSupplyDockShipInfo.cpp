//	tSupplyDockShipInfo.cpp: tSupplyDockShipInfo's members outside every evidenced unit
//	(original file unknown).

#include "unsorted/tSupplyDockShipInfo.h"
#include "unsorted/fn_004D3143.h"

void fn_004d3306( long arg1 );
long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: per-ship names indexed by the ship index, as in the constructor (0x00487784).
extern const char *g_0084bb1c[3];

// Unclaimed: 0x00487be4. The code below compiles to its bytes, but its call at 0x00487c5c reaches
// 0x0045275f, the body the linker shares between vectors, under the name of the fighter list's
// destructor, and nothing the harness can check on its own shows that name there.
tSupplyDockShipInfo::~tSupplyDockShipInfo()
{
	fn_00487d9b( 0 );
	fn_004d3306( (long) g_0084bb1c[m174] );
	for( long i = 0; i < 4; i++ )
	{
		if( m15c[i] )
		{
			delete m15c[i];
			m15c[i] = NULL;
		}
	}
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m15c/m224 uses; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487cb9
void tSupplyDockShipInfo::fn_00487cb9()
{
	if( m224 != -1 )
		m15c[m224]->vfunction4();
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m15c use; sums slot 6 over the item panels.
// FUNCTION: STARFLEETOP 0x00487cd1
long tSupplyDockShipInfo::fn_00487cd1()
{
	long total = 0;
	for( long i = 0; i < 4; i++ )
	{
		if( m15c[i] )
			total += m15c[i]->vfunction6();
	}
	return total;
}

// HYPOTHESIS: each pointer is the first argument to the panel's slot 0.
extern void *g_0084bc40[4];

// FUNCTION: STARFLEETOP 0x00487d25
long tSupplyDockShipInfo::fn_00487d25( long panel )
{
	long shown = -1;
	for( long i = 0; i < 4; ++i )
	{
		if( m15c[i] && ( i == panel || shown == -1 ) )
			shown = i;
		vfunction1( g_0084bc40[i], m15c[i] != 0 );
	}
	fn_00487eff( shown );
	fn_00487d9b( 1 );
	return m224;
}

// HYPOTHESIS: m174 and m224 identify the class. Only the low byte of the argument is used.
// FUNCTION: STARFLEETOP 0x00487d9b
void tSupplyDockShipInfo::fn_00487d9b( unsigned char arg1 )
{
	fn_004d33a8( m174 + 0x11004, arg1 );
	if( !arg1 && m224 != -1 )
	{
		fn_00487f68();
		m224 = -1;
	}
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m224 use; returns the shown item panel's index.
// FUNCTION: STARFLEETOP 0x00487ddd
long tSupplyDockShipInfo::fn_00487ddd()
{
	return m224;
}

// HYPOTHESIS: a member of tSupplyDockShipInfo, since it hands its this to fn_00487eff; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487de4
long tSupplyDockShipInfo::fn_00487de4( long panel )
{
	return fn_00487eff( panel );
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m1bc use; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487df0
long tSupplyDockShipInfo::fn_00487df0()
{
	return m1bc;
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m220 use and its place in the class's address range; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487e45
long tSupplyDockShipInfo::fn_00487e45()
{
	return m220;
}

// FUNCTION: STARFLEETOP 0x00487e4c
void tSupplyDockShipInfo::fn_00487e4c( long arg1 )
{
	fn_00487e64( arg1, fn_00487e45() );
}

// HYPOTHESIS: 0x00487eb6 constructs the string result from the value at +0x190.
// FUNCTION: STARFLEETOP 0x00487eb6
std::string tSupplyDockShipInfo::fn_00487eb6()
{
	return std::string( m178.m18.mCharStr() );
}

// HYPOTHESIS: a member of tSupplyDockShipInfo from the m1b8 use and its place in the class's address range; the symbol table names no class.
// FUNCTION: STARFLEETOP 0x00487ef8
long tSupplyDockShipInfo::fn_00487ef8()
{
	return m1b8;
}

// HYPOTHESIS: shows the item panel of the given index; m16c and m170 hold names.
// FUNCTION: STARFLEETOP 0x00487eff
long tSupplyDockShipInfo::fn_00487eff( long panel )
{
	if( panel != -1 && m15c[panel] )
	{
		if( panel == m224 )
			return m224;
		fn_00487f68();
		m224 = panel;
		m15c[panel]->vfunction1();
	}
	fn_004d3564( (const char *) m16c, (const char *) m170, m224 + 1 );
	return m224;
}

// HYPOTHESIS: hides the shown item panel before another is shown.
// FUNCTION: STARFLEETOP 0x00487f68
void tSupplyDockShipInfo::fn_00487f68()
{
	if( m224 != -1 && m15c[m224] )
		m15c[m224]->vfunction2();
}

// FUNCTION: STARFLEETOP 0x00487f84
void tSupplyDockShipInfo::vfunction1( void *a, bool b )
{
	m08.fn_004d269b( m16c, a, b );
}
