//	tState_EndSkirmish.cpp: tState_EndSkirmish, the state shown when a skirmish ends.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0092deb4.h"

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
