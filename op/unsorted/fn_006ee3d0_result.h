//	fn_006ee3d0_result.h: the counted pointer 0x006ee3d0 returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ee3d0_result_h
#define fn_006ee3d0_result_h 1

#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005d913f_object.h"

// HYPOTHESIS: the object 0x006ee3d0 returns by value: a counted pointer to an
// fn_0046de63_object, cleared when empty and released by its inlined destructor (0x005d9f33).
class fn_006ee3d0_result
{
public:
    fn_006ee3d0_result() : m00(0) {}
    fn_006ee3d0_result(fn_0046de63_object *p) : m00(p ? (::InterlockedIncrement(&p->m04), p) : 0) {}
#ifdef FN_006EE3D0_RESULT_FN_006E3570	// MATCH-ONLY: for 0x006ef120, which returns a buffer's block
    fn_006ee3d0_result(class tObject_006e3240 &buffer);
#endif
    ~fn_006ee3d0_result();
    // HYPOTHESIS: takes a reference on the new object and releases the old one; 0x006e2190
    // expands it, and its body is in that function's unit.
    fn_006ee3d0_result &operator=(fn_0046de63_object *p);
#ifdef FN_006EE3D0_RESULT_EXPANDED
    static void release(fn_0046de63_object *object)
    {
        if (::InterlockedDecrement(&object->m04) <= 0)
            delete (fn_0046de63_Object *)object;
    }
#endif

    fn_0046de63_object *m00;
};

inline fn_006ee3d0_result::~fn_006ee3d0_result()
{
    if (m00)
#ifdef FN_006EE3D0_RESULT_EXPANDED	// MATCH-ONLY: for the unit whose original expands the release
        release(m00);
#else
        ((fn_0046de63_Object *)m00)->fn_0046de63();
#endif
}

#endif
