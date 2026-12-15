//	tSState.h: tSState, the base of the tactical sub-states.
// Evidence:  class (RTTI .?AVtSState@@, vtable 0x007a0a30; original file unknown)

#ifndef tSState_h
#define tSState_h 1

// HYPOTHESIS: only the destructor is declared; tStandardTacticalSubState's destructor inlines it.
class tSState
{
public:
	virtual ~tSState() {}
};

typedef char tSState_size_is_0x4[sizeof(tSState) == 0x4 ? 1 : -1];

#endif	// tSState_h
