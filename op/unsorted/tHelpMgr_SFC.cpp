// Unit:      unsorted/tHelpMgr_SFC.cpp
// Functions: 0x004c4d74 to 0x004c51fb, 16 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define THELPMGR_BASE_INLINE_DESTRUCTOR	// MATCH-ONLY: 0x004c4d90 expands the base's destructor
#include "Tiger/tgStrMgr.h"
#include "unsorted/tApplication.h"
#include "unsorted/tHelpMgr_SFC.h"
#include "unsorted/tListBox_Base.h"	// c_00c69100_Object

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
	// 0x004c4de4: shows a text at a point; tests the return in AL.
	virtual bool vfunction5( tString *text, int x, int y );
};

extern "C" __declspec( dllimport ) unsigned long __stdcall timeGetTime( void );

extern fn_00925370_Object *g_p00925370;
extern fn_00925498_Object *g_p00925498;
#include "unsorted/fn_0067d660_Object.h"





extern fn_0067d660_Object *g_00c690d0;
// The class is in unsorted/tHelpMgr_SFC.h.



// HYPOTHESIS: the base's destructor was inline in the original; only its vftable store is left here.
// FUNCTION: STARFLEETOP 0x004c4d74
// FUNCTION: STARFLEETOP 0x004c4d90
tHelpMgr_SFC::~tHelpMgr_SFC()
{
}

// HYPOTHESIS: the letters a name's prefix may start with, 17 of them.
extern const char g_007a3768[];
extern char g_009251b0[];

char *fn_004c4f13( void *object );

// FUNCTION: STARFLEETOP 0x004c4de4
void tHelpMgr_SFC::fn_004c4de4( void )
{
	if ( m14 )
	{
		unsigned long now = timeGetTime();
		if ( now - m14 >= (unsigned long)( m10 ? 100 : 800 ) )
		{
			m14 = 0;
			m10 = 0;
			void *target = fn_004c51d6();
			if ( target )
			{
				char *name = fn_004c4f13( target );
				if ( !name )
					name = m90.mCharStr();
				if ( name )
				{
					if ( *name == '~' )
						m64 = name + 1;
					else
					{
						tStrMgrCore *strings = &m20;
						m64 = strings->mGetString( name );
					}
					if ( m64.mStrLen() )
					{
						if ( m64[0] == '?' )
						{
							if ( !m8c )
								return;
							m64 = "QuickTip for ";
							m64 += name;
						}
						else if ( m64[0] == '*' )
							return;
					}
					if ( g_p00925498->vfunction5( &m64, m08, m0c ) )
					{
						m1c = (int)target;
						m18 = now;
					}
				}
			}
		}
	}
	else if ( m18 && timeGetTime() - m18 > 6000 )
		fn_004c5049();
}

// Gives the name of an object's asset without its prefix ("XX_" or "X#"), or 0.
// HYPOTHESIS: the parameter's type; the object is what 0x004c51d6 returns, and +0x48 is a
// tVisObject's asset id.
// FUNCTION: STARFLEETOP 0x004c4f13
char *fn_004c4f13( void *object )
{
	c_00677060_Result *found = g_00c69100.fn_00677060( ( (tVisObject *)object )->field_48 );
	if ( found )
	{
		int length = found->field_08.mStrLen();
		if ( length > 0 )
		{
			found->field_08.mCopyCharStr( g_009251b0, 0x103 );
			if ( length > 3 && g_009251b0[2] == '_' )
			{
				for ( int i = 0; i < 17; i++ )
				{
					if ( g_009251b0[0] == g_007a3768[i] && g_009251b0[1] == g_007a3768[i] )
						return g_009251b0 + 3;
				}
			}
			else if ( length > 2 && g_009251b0[1] == '#' )
			{
				for ( int i = 0; i < 17; i++ )
				{
					if ( g_009251b0[0] == g_007a3768[i] )
						return g_009251b0 + 2;
				}
			}
			return g_009251b0;
		}
	}
	return 0;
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
