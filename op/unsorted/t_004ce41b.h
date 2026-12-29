//	t_004ce41b.h: the class of seven words whose constructor is 0x004ce41b.
// Evidence:  its own functions (original class unknown)

#ifndef t_004ce41b_h
#define t_004ce41b_h 1

#include "unsorted/t_004ce434.h"

// HYPOTHESIS: seven fields are initialized at 0x004ce41b.
struct t_004ce41b
{
    t_004ce434_target *field_00;
    int field_04, field_08, field_0c, field_10, field_14, field_18;
    t_004ce41b();
    // body at 0x004ce434
    ~t_004ce41b();
};

#endif	// t_004ce41b_h
