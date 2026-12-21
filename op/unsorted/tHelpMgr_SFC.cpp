// Unit:      unsorted/tHelpMgr_SFC.cpp
// Functions: 0x004c4d74 to 0x004c51fb, 16 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tgStrMgr.h"
#include "unsorted/tApplication.h"
#include "unsorted/tHelpMgr_SFC.h"

// HYPOTHESIS: the two objects initialised here are of classes not recovered; each is only known
// by the virtuals called here, and the first one's second returns a one-byte success flag.
class fn_00925370_Object
{
public:
	virtual void vfunction1( void );
	virtual unsigned char vfunction2( void );
	virtual void vfunction3( void );
	// 0x004c510c tests the return in AL.
	virtual unsigned char vfunction4( void );
	virtual void vfunction5( void );
	virtual void vfunction6( int, int, int );
	virtual void vfunction7( void );
};

class fn_00925498_Object
{
public:
	virtual void vfunction1( void );
	virtual void vfunction2( void );
	virtual void vfunction3( void );
	virtual void vfunction4( void );
};

extern "C" __declspec( dllimport ) unsigned long __stdcall timeGetTime( void );

extern fn_00925370_Object *g_p00925370;
extern fn_00925498_Object *g_p00925498;
// HYPOTHESIS: the object at 0x00c690d0; 0x0067d660 returns the next object for two ids.
class fn_0067d660_Object
{
public:
	fn_0067d660_Object *fn_0067d660( int, int );
};
extern fn_0067d660_Object *g_00c690d0;
// The class is in unsorted/tHelpMgr_SFC.h.



// HYPOTHESIS: the original inlined the base destructor, leaving only its vftable store.
// FUNCTION: STARFLEETOP 0x004c4d74
// FUNCTION: STARFLEETOP 0x004c4d90
tHelpMgr_SFC::~tHelpMgr_SFC()
{
}

// FUNCTION: STARFLEETOP 0x004c4fbb
unsigned char tHelpMgr_SFC::fn_004c4fbb( void )
{
	if ( !g_p00925370->vfunction2() )
		return 0;

	g_p00925498->vfunction2();

	tStrMgrCore *strings = &m20;
	strings->mLoadStringFile( "assets/strings/quicktips.txt", false );

	m8c = g_p008cc580->vfunction5( "Debug", "UIDebug", 0 );
	return 1;
}

// FUNCTION: STARFLEETOP 0x004c500b
void tHelpMgr_SFC::fn_004c500b( void )
{
	tStrMgrCore *strings = &m20;
	strings->mDone();

	g_p00925498->vfunction3();
	g_p00925370->vfunction3();
}

// FUNCTION: STARFLEETOP 0x004c502a
void tHelpMgr_SFC::fn_004c502a( void )
{
	g_p00925370->vfunction4();
}

// FUNCTION: STARFLEETOP 0x004c5035
void tHelpMgr_SFC::fn_004c5035( void )
{
	g_p00925370->vfunction7();
}

// FUNCTION: STARFLEETOP 0x004c5040
unsigned char tHelpMgr_SFC::fn_004c5040( void )
{
	return m1c != 0;
}

// FUNCTION: STARFLEETOP 0x004c5049
void tHelpMgr_SFC::fn_004c5049( void )
{
	if ( m1c != 0 )
	{
		m1c = 0;
		m90 = "";
		m10 = timeGetTime();
		m18 = 0;
		g_p00925498->vfunction4();
	}
}

// FUNCTION: STARFLEETOP 0x004c5080
void tHelpMgr_SFC::fn_004c5080( void )
{
	fn_004c5049();
	fn_004c5035();
}

// FUNCTION: STARFLEETOP 0x004c5091
void tHelpMgr_SFC::fn_004c5091( unsigned char enable )
{
	m04 = enable;
	if ( !enable )
	{
		fn_004c5049();
		m10 = 0;
		m14 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004c50b0
void tHelpMgr_SFC::fn_004c50b0( int a, int b, int c )
{
	fn_004c5049();
	g_p00925370->vfunction6( a, b, c );
}

// FUNCTION: STARFLEETOP 0x004c50cf
unsigned char tHelpMgr_SFC::fn_004c50cf( int *event )
{
	unsigned char changed;
	if ( event[0] >= 1 && event[0] <= 7 )
	{
		if ( event[0] == 7 && m08 == event[1] && m0c == event[2] )
			return 0;
		m08 = event[1];
		m0c = event[2];
		changed = 1;
	}
	else
		changed = 0;
	if ( g_p00925370->vfunction4() || !changed )
		return 0;
	switch ( event[0] )
	{
	case 7:
		{
			void *target = fn_004c51d6();
			if ( m1c )
			{
				if ( m1c == (int)target )
					return 0;
				fn_004c5049();
			}
			if ( !m04 )
				return 0;
			if ( target )
			{
				m14 = timeGetTime();
				if ( m10 )
					m10 = m14;
			}
			else if ( m10 )
			{
				if ( timeGetTime() - m10 > 100 )
					m10 = 0;
			}
			else
				m14 = 0;
		}
		break;
	case 3:
		if ( fn_004c51d6() )
		{
			fn_004c5049();
			m10 = 0;
			m14 = 0;
			return 1;
		}
		break;
	case 1:
	case 2:
	case 4:
	case 5:
	case 6:
		if ( m1c )
		{
			fn_004c5049();
			m10 = 0;
		}
		break;
	}
	return 0;
}

// HYPOTHESIS: a tHelpMgr_SFC member by its place in the unit; the symbol table gives no class.
// FUNCTION: STARFLEETOP 0x004c51d6
void *tHelpMgr_SFC::fn_004c51d6( void )
{
	fn_0067d660_Object *last = 0;
	for ( fn_0067d660_Object *p = g_00c690d0; p != 0; p = p->fn_0067d660( m08, m0c ) )
		last = p;
	return last;
}

// FUNCTION: STARFLEETOP 0x004c51fb
void tHelpMgr_SFC::fn_004c51fb( const char *text )
{
	if ( m90 != text && m1c != 0 )
		fn_004c5049();
	m90 = text;
}
