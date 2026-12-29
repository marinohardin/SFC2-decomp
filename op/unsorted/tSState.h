//	tSState.h: tSState, the base of the tactical sub-states.
// Evidence:  class (RTTI .?AVtSState@@, vtable 0x007a0a30; original file unknown)

#ifndef tSState_h
#define tSState_h 1

class fn_004bc976_Node;

// HYPOTHESIS: the constructor and the word it clears are read from 0x00499165.
class tSState
{
public:
	tSState() : field_04(0) {}
	virtual ~tSState();

	fn_004bc976_Node *field_04;	// the next node of the list
};

// MATCH-ONLY: the body is empty in the original: the deleting destructor built from it is exact.
// FUNCTION: STARFLEETOP 0x004991aa
// FUNCTION: STARFLEETOP 0x004991a3
inline tSState::~tSState()
{
}

typedef char tSState_size_is_0x8[sizeof(tSState) == 0x8 ? 1 : -1];

#endif	// tSState_h
