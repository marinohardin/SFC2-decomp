//	tState_EndSkirmish.cpp: tState_EndSkirmish, the state shown when a skirmish ends.
// Evidence:  class (RTTI; original file unknown)

#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0092deb4.h"

// 0x00495fb6 binds eight name/group pairs followed by eight string values.
extern const char *g_0084eb28[8][2];
extern const char *g_0084eb68[8];

// HYPOTHESIS: derives from tGameState, whose slots 3 and 12 this class overrides, and adds slots 19
// and 20; only the members the recovered bodies need are declared.
class tState_EndSkirmish : public tGameState
{
public:
	tState_EndSkirmish();
	virtual bool vfunction4();					// slot 3, 0x00495e6d
	virtual char *vfunction13();				// slot 12, 0x00495df1
	virtual void vfunction20();
	virtual void vfunction21();

	// HYPOTHESIS: a name handed to fn_004d32c4, as the other states' control names are.
	const char *m_0c;
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00495df1
char *tState_EndSkirmish::vfunction13()
{
	return "EndSkirmish";
}

// FUNCTION: STARFLEETOP 0x00495e6d
bool tState_EndSkirmish::vfunction4()
{
	vfunction21();
	fn_004d32c4( m_0c );
	gObject_0092deb4->vfunction107();
	return true;
}

// FUNCTION: STARFLEETOP 0x00495f88
tState_EndSkirmish::tState_EndSkirmish()
{
}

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
