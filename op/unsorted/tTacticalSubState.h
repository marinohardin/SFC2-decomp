//	tTacticalSubState.h: tTacticalSubState, a sub-state of the tactical game state.
// Evidence:  class (RTTI .?AVtTacticalSubState@@, parent tSState, vtable 0x007a0a0c; original
//            file unknown)

#ifndef tTacticalSubState_h
#define tTacticalSubState_h 1

#include "unsorted/tSState.h"

// HYPOTHESIS: the destructor's base class chain is not declared yet; its inlined destructor
// calls fn_0040c79c with the object at 0x0091a1e0.
extern int g_0091a1e0;
void __stdcall fn_0040c79c(void *);

// HYPOTHESIS: no member is declared; the class recovery's estimate of 8 bytes is not confirmed
// by any function, and tStandardTacticalSubState's exact destructor needs none.
class tTacticalSubState : public tSState
{
public:
	virtual ~tTacticalSubState();
};

// FUNCTION: STARFLEETOP 0x004991c7
// FUNCTION: STARFLEETOP 0x004991e3
inline tTacticalSubState::~tTacticalSubState()
{
	fn_0040c79c(&g_0091a1e0);
}

typedef char tTacticalSubState_size_is_0x4[sizeof(tTacticalSubState) == 0x4 ? 1 : -1];

#endif	// tTacticalSubState_h
