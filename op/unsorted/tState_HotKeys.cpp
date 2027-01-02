// Unit:      unsorted/tState_HotKeys.cpp
// Functions: 0x0046adf5 to 0x0046b421, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tGameState.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/Object_004c5b85.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueI.h"
#include "unsorted/s_00844ed0_entry.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: derives from tGameState, as the other states do; only the slots recovered here
// are declared.
class tState_HotKeys : public tGameState
{
public:
	tState_HotKeys();
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();	// slot 3
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15(c_0046aa10_message *msg);

	// HYPOTHESIS: the return types.
	void fn_0046b0f7();
	void fn_0046b363(int param_1);

	// HYPOTHESIS: meanings guessed from use: +0x10 is the value of the "OptionsTabs" radio, +0x14
	// a screen's name, +0x18 the number of the binding being set, or -1.
	int m_0c;
	int m_10;
	const char *m_14;
	int m_18;
};

// HYPOTHESIS: a global tMatrix at 0x0090e038; its name is not known.
// FUNCTION: STARFLEETOP 0x0046add2
// FUNCTION: STARFLEETOP 0x0046ade3
tMatrix g_0090e038;

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x0046adf5
char *tState_HotKeys::vfunction13()
{
	return "HotKeys";
}

// HYPOTHESIS: a list of names that a zero ends, one for each binding from 0x10004 on.
extern const char *g_00845c00[];
// HYPOTHESIS: 81 controls, each with its group; g_00845c00 follows them.
extern s_00844ed0_entry g_00845978[ 81 ];
extern Object_004c5b85 *g_0090e07c;
extern const char g_00843f64[];	// "Options"
extern const char g_00846b7c[];	// "OptionsTabs"

// HYPOTHESIS: makes the table of the keys that cannot be bound, each with a zero id, then
// registers the screen's controls and shows it.
// FUNCTION: STARFLEETOP 0x0046adfb
bool tState_HotKeys::vfunction2()
{
	if ( !g_0090e07c )
	{
		g_0090e07c = new Object_004c5b85;
		if ( g_0090e07c )
		{
			g_0090e07c->fn_004c5c33( '1', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '2', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '3', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '4', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '5', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '6', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '7', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '8', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x10f, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x110, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x111, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x112, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x113, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x114, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x115, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x116, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x117, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x118, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x119, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x108, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x107, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x106, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( 0x105, 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '-', 0, 0, 0, 0 );
			g_0090e07c->fn_004c5c33( '=', 0, 0, 0, 0 );
		}
	}

	int i;
	for ( i = 0; i < 81; i++ )
		fn_004d35e3( g_00845978[i].name, g_00845978[i].group, 0 );
	for ( i = 0; g_00845c00[i] != 0; i++ )
		fn_004d35ac( new tValueI<tString>, g_00845c00[i] );

	m_14 = g_00843f64;
	fn_004d31ed( g_00843f64, 1, 0, 640, 480 );
	fn_004d3564( g_00843f64, g_00846b7c, m_10 );
	m_14 = 0;
	fn_0046b363( m_10 );
	fn_0046b0f7();
	m_18 = -1;
	return true;
}

int fn_0046b18d( int key );
void fn_004b3055();

// FUNCTION: STARFLEETOP 0x0046b0f7
void tState_HotKeys::fn_0046b0f7()
{
	if ( !g_00919b44 )
	{
		fn_004b3055();
		if ( !g_00919b44 )
			return;
	}

	for ( int i = 0; g_00845c00[i] != 0; i++ )
	{
		int key = fn_0046b18d( i + 0x10004 );
		if ( key )
		{
			const char *text = (const char *)( (Object_004c5b85 *)g_00919b44 )->fn_004c5d2e( key, 0 );
			if ( !text )
				text = " ";
			fn_004d3179( g_00845c00[i], text );
		}
	}
}

// HYPOTHESIS: a table of word pairs (key, value) that a zero key ends.
extern int g_00845d30[][2];

// HYPOTHESIS: returns the value paired with the key, or zero; types are guessed.
// FUNCTION: STARFLEETOP 0x0046b18d
int fn_0046b18d(int key)
{
	for (int i = 0; g_00845d30[i][0] != 0; i++)
	{
		if (g_00845d30[i][0] == key)
			return g_00845d30[i][1];
	}
	return 0;
}

// HYPOTHESIS: 81 pairs whose first word is a control's name; g_00845c00 follows them.
extern const char *g_0084597c[];

// FUNCTION: STARFLEETOP 0x0046b1b9
bool tState_HotKeys::vfunction4()
{
	for ( const char **p = g_0084597c; (int)p < (int)( g_0084597c + 162 ); p += 2 )
		fn_004d35fa( *p );

	for ( int i = 0; g_00845c00[i] != 0; i++ )
		delete fn_004d35bf( g_00845c00[i], false );

	fn_004d32c4( g_00843f64 );
	fn_004d32c4( m_14 );
	return true;
}

char fn_0046a713();
void fn_004b2fe6();

// HYPOTHESIS: the ids 0x10004 to 0x1004e select the binding to set; the object at 0x00919b44 is
// the one the functions of fn_004C5B85.cpp work on, declared twice until its class is known.
// MATCH-ONLY: the first case ends in continue, not break: it decides which copy of the shared
// call to 0x0046a713 the compiler keeps.
// FUNCTION: STARFLEETOP 0x0046b21f
void tState_HotKeys::vfunction3()
{
	c_0046aa10_message msg;
	while ( fn_0046aa10( &msg ) )
	{
		switch ( msg.id )
		{
		case 0x10002:
			fn_004b2fe6();
			fn_0046a713();
			continue;
		case 0x10001:
			fn_004b3055();
			fn_0046a713();
			break;
		case 0x10000:
			fn_0046b363( fn_004d3551( (long)g_00843f64, (long)g_00846b7c ) );
			break;
		case 0x10004: case 0x10005: case 0x10006: case 0x10007: case 0x10008:
		case 0x10009: case 0x1000a: case 0x1000b: case 0x1000c: case 0x1000d:
		case 0x1000e: case 0x1000f: case 0x10010: case 0x10011: case 0x10012:
		case 0x10013: case 0x10014: case 0x10015: case 0x10016: case 0x10017:
		case 0x10018: case 0x10019: case 0x1001a: case 0x1001b: case 0x1001c:
		case 0x1001d: case 0x1001e: case 0x1001f: case 0x10020: case 0x10021:
		case 0x10022: case 0x10023: case 0x10024: case 0x10025: case 0x10026:
		case 0x10027: case 0x10028: case 0x10029: case 0x1002a: case 0x1002b:
		case 0x1002c: case 0x1002d: case 0x1002e: case 0x1002f: case 0x10030:
		case 0x10031: case 0x10032: case 0x10033: case 0x10034: case 0x10035:
		case 0x10036: case 0x10037: case 0x10038: case 0x10039: case 0x1003a:
		case 0x1003b: case 0x1003c: case 0x1003d: case 0x1003e: case 0x1003f:
		case 0x10040: case 0x10041: case 0x10042: case 0x10043: case 0x10044:
		case 0x10045: case 0x10046: case 0x10047: case 0x10048: case 0x10049:
		case 0x1004a: case 0x1004b: case 0x1004c: case 0x1004d: case 0x1004e:
			m_18 = msg.id - 0x10004;
			break;
		case 0x10051:
			g_p0096d5d8->m20 = fn_004d3551( (long)m_14, (long)"CrewToggle" ) - 1;
			// falls through
		case 0x10003:
			{
				int key = fn_0046b18d( m_18 + 0x10004 );
				if ( key )
				{
					( (Object_004c5b85 *)g_00919b44 )->fn_004c5c33( msg.m_04, key, 0, 0, 0 );
					fn_0046b0f7();
				}
				m_18 = -1;
			}
			break;
		case 0x10050:
			fn_0046b363( 1 );
			break;
		case 0x1004f:
			fn_0046b363( 11 );
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0046b325
void tState_HotKeys::vfunction15(c_0046aa10_message *msg)
{
	if ( msg->m_04 != 0x103 )
	{
		if ( m_18 >= 0 )
		{
			if ( g_0090e07c )
				g_0090e07c->fn_004c5ca1( (int)msg );
			if ( msg->id == 0x100 )
				msg->id = 0x10003;
		}
	}
	else
		msg->id = 0x10001;
}

// HYPOTHESIS: the names of the screens, by the number of the tab.
extern const char *g_00845f90[];

// FUNCTION: STARFLEETOP 0x0046b363
void tState_HotKeys::fn_0046b363(int param_1)
{
	if ( param_1 == 11 )
		fn_004d32c4( "Options" );
	else if ( m_10 == 11 )
		fn_004d31ed( "Options", 1, 0, 640, 480 );

	if ( m_14 )
		fn_004d32c4( m_14 );

	m_10 = param_1;
	m_14 = g_00845f90[param_1];
	fn_004d31ed( m_14, 1, 0, 640, 480 );

	if ( param_1 == 11 )
		fn_004d3564( m_14, "CrewToggle", g_p0096d5d8->m20 + 1 );
	else if ( m_10 == 11 )
		fn_004d31ed( "Options", 1, 0, 640, 480 );
}

// FUNCTION: STARFLEETOP 0x0046b446
// FUNCTION: STARFLEETOP 0x0046b43a
// FUNCTION: STARFLEETOP 0x0046b417
tState_HotKeys g_0090e018;

// FUNCTION: STARFLEETOP 0x0046b421
tState_HotKeys::tState_HotKeys()
{
	m_10 = 1;
}
