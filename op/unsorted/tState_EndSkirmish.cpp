//	tState_EndSkirmish.cpp: tState_EndSkirmish, the state shown when a skirmish ends.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"

// HYPOTHESIS: derives from tGameState, whose slot 12 this class overrides; only the members the
// recovered bodies need are declared.
class tState_EndSkirmish : public tGameState
{
public:
	virtual char *vfunction13();				// slot 12, 0x00495df1
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00495df1
char *tState_EndSkirmish::vfunction13()
{
	return "EndSkirmish";
}
