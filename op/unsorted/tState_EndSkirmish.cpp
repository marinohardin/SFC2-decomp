//	tState_EndSkirmish.cpp: tState_EndSkirmish, the state shown when a skirmish ends.
// Evidence:  class (RTTI; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/C_00c3a80c.h"

bool fn_0046a62d( char *name );
void fn_0046a741();

// fn_00607150_class is in unsorted/fn_00607150_class.h; empty lines keep the line numbers.
#include "unsorted/fn_00607150_class.h"




fn_00607150_class *fn_00607150();

// The writable text "Auto1.rec".
extern char g_0083f050[];

// 0x00495fb6 binds eight name/group pairs followed by eight string values.
extern const char *g_0084eb28[8][2];
extern const char *g_0084eb68[8];
// The third argument 0x00495df7 hands to fn_004d31ed.
extern char g_0084eb88[];

// HYPOTHESIS: derives from tGameState, whose slots 2, 3 and 12 this class overrides, and adds slots
// 19 and 20; only the members the recovered bodies need are declared.
class tState_EndSkirmish : public tGameState
{
public:
	tState_EndSkirmish();
	virtual bool vfunction2();					// slot 1, 0x00495df7
	virtual void vfunction3();					// slot 2, 0x00495e90
	virtual bool vfunction4();					// slot 3, 0x00495e6d
	virtual char *vfunction13();				// slot 12, 0x00495df1
	virtual void vfunction20();
	virtual void vfunction21();

	// HYPOTHESIS: a name handed to fn_004d32c4, as the other states' control names are.
	const char *m_0c;
};

// HYPOTHESIS: a global matrix at 0x009170b8; its name is not known.
// FUNCTION: STARFLEETOP 0x00495dce
// FUNCTION: STARFLEETOP 0x00495ddf
tMatrix g_009170b8;

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00495df1
char *tState_EndSkirmish::vfunction13()
{
	return "EndSkirmish";
}

// FUNCTION: STARFLEETOP 0x00495df7
bool tState_EndSkirmish::vfunction2()
{
	vfunction20();
	if ( g_00c3a80c )
		((C_0060c1c7 *)g_00c3a80c)->fn_0060c1c7();
	m_0c = "debriefing";
	fn_004d31ed( m_0c, 1, g_0084eb88, 640, 480 );
	if ( g_00c3a80c )
		g_00c3a80c->fn_0060c51d( true );
	gObject_0096ed60.fn_0052bf32();
	fn_004d34c5( 0x10006, !gObject_0092deb4->vfunction29() );
	return true;
}

// FUNCTION: STARFLEETOP 0x00495e6d
bool tState_EndSkirmish::vfunction4()
{
	vfunction21();
	fn_004d32c4( m_0c );
	gObject_0092deb4->vfunction107();
	return true;
}

// HYPOTHESIS: the object at 0x0090bed8 is declared as fn_0090bed8_type; 0x0045d432 is a member of
// fn_0045d3ad_Object, so the two are likely one class.
// FUNCTION: STARFLEETOP 0x00495e90
void tState_EndSkirmish::vfunction3()
{
	c_0046aa10_message msg;

	while ( fn_0046aa10( &msg ) )
	{
		switch ( msg.id )
		{
		case 0x10006:
			if ( !gNetControl.fn_00434439( g_0083f050 ) )
				break;
			fn_0046a62d( "tactical" );
			return;

		case 0x10005:
			((fn_0045d3ad_Object *)&g_0090bed8)->fn_0045d432( 9 );
			gObject_0092deb4->vfunction108();
			gObject_0090b730.fn_0060c97e();
			gObject_0096ed60.fn_0052c2bc();
			fn_0046a62d( "tactical" );
			return;

		case 0x102:
		case 0x105:
			if ( !fn_00607150()->fn_006071da() )
			{
				if ( gObject_0092deb4->vfunction7() == 2 )
					fn_0046a62d( "TutorialSelector" );
				else
					fn_0046a62d( "skirmish" );
				fn_0046a741();
			}
			return;
		}
	}
}

// HYPOTHESIS: a global tState_EndSkirmish at 0x009170a8; its name is not known.
// FUNCTION: STARFLEETOP 0x00495f7e
// FUNCTION: STARFLEETOP 0x00495f72
// FUNCTION: STARFLEETOP 0x00495f68
tState_EndSkirmish g_009170a8;

// FUNCTION: STARFLEETOP 0x00495f88
tState_EndSkirmish::tState_EndSkirmish()
{
}

// FUNCTION: STARFLEETOP 0x00495f9a ??_GtState_EndSkirmish@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00495fb6
void tState_EndSkirmish::vfunction20()
{
	int i;
	for ( i = 0; i < 8; i++ )
		fn_004d35e3( g_0084eb28[i][0], g_0084eb28[i][1], 0 );

	for ( i = 0; i < 8; i++ )
		fn_004d35ac( new tValueI<tString>, g_0084eb68[i] );
}

// FUNCTION: STARFLEETOP 0x00496040
void tState_EndSkirmish::vfunction21()
{
	int i;
	for ( i = 0; i < 8; i++ )
		fn_004d35fa( g_0084eb28[i][1] );

	for ( i = 0; i < 8; i++ )
		delete fn_004d35bf( g_0084eb68[i], false );
}
