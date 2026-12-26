//	fn_006785c0_StringVector.h: the vector whose destructor is STARFLEETOP 0x006785c0.

#ifndef fn_006785c0_StringVector_h
#define fn_006785c0_StringVector_h 1

#include <utility>
#include "Tiger/tstring.h"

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

#endif	// fn_006785c0_StringVector_h
