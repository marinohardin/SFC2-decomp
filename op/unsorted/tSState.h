//	tSState.h: tSState, the base of the tactical sub-states.
// Evidence:  class (RTTI .?AVtSState@@, vtable 0x007a0a30; original file unknown)

#ifndef tSState_h
#define tSState_h 1

// HYPOTHESIS: no member is declared; the constructor (inlined at 0x004bc9c7) clears the word at +4,
// the link of the list node (unsorted/fn_004bc976_Node.h).
class tSState
{
public:
	tSState() { ( (int *)this )[ 1 ] = 0; }
	virtual ~tSState();
};

// MATCH-ONLY: the body is empty in the original: the deleting destructor built from it is exact.
// FUNCTION: STARFLEETOP 0x004991aa
// FUNCTION: STARFLEETOP 0x004991a3
inline tSState::~tSState()
{
}

typedef char tSState_size_is_0x4[sizeof(tSState) == 0x4 ? 1 : -1];

#endif	// tSState_h
