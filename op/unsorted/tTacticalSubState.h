//	tTacticalSubState.h: tTacticalSubState, a sub-state of the tactical game state.
// Evidence:  class (RTTI .?AVtTacticalSubState@@, parent tSState, vtable 0x007a0a0c; original
//            file unknown)

#ifndef tTacticalSubState_h
#define tTacticalSubState_h 1

#include "unsorted/tSState.h"
#include "unsorted/fn_004bc976_Node.h"

// HYPOTHESIS: the destructor's base class chain is not declared yet; its inlined destructor
// takes the object off the list at 0x0091a1e0 (fn_0040c79c).
extern int g_0091a1e0;

// HYPOTHESIS: the constructor puts the object on the list at 0x0091a1e0 (fn_0040c78e, 0x00499165).
class tTacticalSubState : public tSState
{
public:
	tTacticalSubState()
	{
		((fn_004bc976_Node *)this)->fn_0040c78e((fn_004bc976_Node **)&g_0091a1e0);
	}
	virtual ~tTacticalSubState();
};

// FUNCTION: STARFLEETOP 0x004991c7
// FUNCTION: STARFLEETOP 0x004991e3
inline tTacticalSubState::~tTacticalSubState()
{
	((fn_004bc976_Node *)this)->fn_0040c79c((fn_004bc976_Node **)&g_0091a1e0);
}

typedef char tTacticalSubState_size_is_0x8[sizeof(tTacticalSubState) == 0x8 ? 1 : -1];

#endif	// tTacticalSubState_h
