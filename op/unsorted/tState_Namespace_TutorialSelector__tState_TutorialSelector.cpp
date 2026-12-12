// Unit:      unsorted/tState_Namespace_TutorialSelector__tState_TutorialSelector.cpp
// Functions: 0x004881bd to 0x00488959, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_004D3143.h"

void fn_004d3306( long arg1 );

// HYPOTHESIS: a free function, as fn_0048575c of tState_SupplyDock.
void fn_0048843b();

// HYPOTHESIS: eleven name/group pairs, with group pointers from 0x0084c1e4 at stride eight.
extern const char *g_0084c1e0[11][2];

// The state's name: a pointer to the string "TutorialSelector" (exe 0x0084c270).
extern char *g_0084c270;

// HYPOTHESIS: a table of strings from 0x00915908 up to 0x00915c50, the end address of the
// loop in fn_004886b0.
extern tString g_00915908[];

namespace tState_Namespace_TutorialSelector
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_TutorialSelector : public tGameState
{
public:
	virtual bool vfunction4();
	virtual char *vfunction13();
	void fn_00488323();

	char field_0c[0xb4 - 0x0c];
	// The constructor stores the tValue<long> vtable (0x0079955c) at +0xb4.
	tValue<long> field_b4;
};

// FUNCTION: STARFLEETOP 0x0048831d
char *tState_TutorialSelector::vfunction13()
{
	return g_0084c270;
}

// The call at 0x004884d8 passes the state. The three tValueI<tString> vtables
// (0x0079b8a4) belong to the allocated values, not the receiver.
// FUNCTION: STARFLEETOP 0x00488323
void tState_TutorialSelector::fn_00488323()
{
	for ( int i = 0; i < 11; i++ )
		fn_004d35e3( g_0084c1e0[i][0], g_0084c1e0[i][1], 0 );

	fn_004d35ac( new tValueI<tString>, "VersionString" );
	fn_004d35ac( new tValueI<tString>, "TutorialDetailsTitle" );
	fn_004d35ac( new tValueI<tString>, "TutorialDetails" );
	fn_004d35ac( &field_b4, "RaceLogo" );
}

}

// FUNCTION: STARFLEETOP 0x0048843b
void fn_0048843b()
{
	for ( int i = 0; i < 11; i++ )
		fn_004d35fa( g_0084c1e0[i][1] );

	delete fn_004d35bf( "VersionString", false );
	delete fn_004d35bf( "TutorialDetailsTitle", false );
	delete fn_004d35bf( "TutorialDetails", false );
	fn_004d35bf( "RaceLogo", false );
}

// HYPOTHESIS: __stdcall free function. The original pops its one argument and never reads
// ecx, so it could also be a member that does not use this; the symbol table gives no class.
// FUNCTION: STARFLEETOP 0x004886b0
int __stdcall fn_004886b0(const tString &name)
{
	for (int i = 0; i < 21; i++)
	{
		if (name == g_00915908[i])
			return i;
	}
	return 0;
}

// HYPOTHESIS: __stdcall free function, as fn_004886b0; copies out the string for the lowest
// set bit among the first 21.
// FUNCTION: STARFLEETOP 0x004886e0
void __stdcall fn_004886e0(unsigned long flags, tString &name)
{
	int i;
	for (i = 0; i < 21; i++)
	{
		if (flags & (1 << i))
			break;
	}
	name = g_00915908[i];
}

namespace tState_Namespace_TutorialSelector
{

// FUNCTION: STARFLEETOP 0x00488934
bool tState_TutorialSelector::vfunction4()
{
	fn_0048843b();
	fn_004d3306( (long) "TutorialList" );
	fn_004d32c4( vfunction13() );
	return true;
}

}
