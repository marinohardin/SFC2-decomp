//	fn_006785c0_StringVector.h: the vector whose destructor is STARFLEETOP 0x006785c0.

#ifndef fn_006785c0_StringVector_h
#define fn_006785c0_StringVector_h 1

#include <utility>
#include "Tiger/tstring.h"

// MATCH-ONLY: the element's destructors are folded with those of other pairs. 0x0067e430 calls the
// deleting one (0x006848e0), known by the name of the pair with a tState pointer; its unit sets the switch.
#ifdef fn_006785c0_STATE_PAIR
class tState;
typedef std::pair<const tString, tState*> fn_006785c0_pair;
#else
typedef std::pair<const tString, int> fn_006785c0_pair;
#endif

// HYPOTHESIS: the original is an instantiated std::vector<tString> member (its clear-and-free
// code); written here as a plain class because the annotation cannot sit on a template member.
class fn_006785c0_StringVector
{
public:
    int field_0;
    std::pair<const tString, int>* field_4;
    std::pair<const tString, int>* field_8;
    std::pair<const tString, int>* field_C;
    void fn_006785c0();
};

// MATCH-ONLY: inline, as the original expands it at one of the two returns of 0x0067e430 and calls it
// at the other; unsorted/fn_00678270.cpp makes VC6 emit the copy out of line.
// FUNCTION: STARFLEETOP 0x006785c0
inline void fn_006785c0_StringVector::fn_006785c0()
{
    std::pair<const tString, int>* end = field_8;
    for (std::pair<const tString, int>* p = field_4; p != end; p = (std::pair<const tString, int>*)((char*)p + 0x30))
        ((fn_006785c0_pair*)p)->~pair();
    operator delete(field_4);
    field_C = field_8 = field_4 = 0;
}

#endif	// fn_006785c0_StringVector_h
