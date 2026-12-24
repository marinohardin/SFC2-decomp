//	fn_005d91cc_object.h: a counted pointer to an fn_0046de63_object.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d91cc_object_h
#define fn_005d91cc_object_h 1

#include "unsorted/fn_005d913f_object.h"

// HYPOTHESIS: a counted pointer to an fn_0046de63_object held at +0x00; this assigns a
// raw pointer, taking a reference on the new one and releasing the old.
class fn_005d91cc_object
{
public:
    fn_005d91cc_object() : m00(0) {}
    // HYPOTHESIS: inline; the unwind states of 0x005d7616 count one for each such member.
    ~fn_005d91cc_object() { if (m00) m00->FUN_0046de63(); }
    fn_0046de63_object *operator=(fn_0046de63_object *p);

    fn_0046de63_object *m00;
};

#endif
