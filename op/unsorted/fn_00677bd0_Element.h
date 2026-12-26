//	fn_00677bd0_Element.h: the 0x34-byte element whose constructor is 0x00677bd0.
//	Moved from unsorted/fn_00677000.cpp so unsorted/fn_00678270.cpp can read it.

#ifndef fn_00677bd0_Element_h
#define fn_00677bd0_Element_h 1

#include "Tiger/tstring.h"

class tStream;

// HYPOTHESIS: 0x34-byte element: a string followed by a second, zero-initialised field group.
struct fn_00677bd0_Element
{
    tString name;
    int field_a;
    int field_b;
    int field_c;
    fn_00677bd0_Element();
    void fn_00677bf0(tStream* stream);
};

#endif	// fn_00677bd0_Element_h
