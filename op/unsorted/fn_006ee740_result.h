//	fn_006ee740_result.h: the counted pointer 0x006ee740 returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ee740_result_h
#define fn_006ee740_result_h 1

#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005d913f_object.h"
#include "unsorted/fn_006ee3d0_result.h"

// HYPOTHESIS: the object 0x006ee740 returns by value: a counted pointer to an
// fn_0046de63_object, released by its inlined destructor. It may be the same type as
// fn_006ee3d0_result.
class fn_006ee740_result
{
public:
    fn_006ee740_result(fn_0046de63_object *p) : m00(p ? (::InterlockedIncrement(&p->m04), p) : 0) {}
    ~fn_006ee740_result();

    fn_0046de63_object *m00;
};

inline fn_006ee740_result::~fn_006ee740_result()
{
    if (m00)
#ifdef FN_006EE3D0_RESULT_EXPANDED	// MATCH-ONLY: for the unit whose original expands the release
        fn_006ee3d0_result::release(m00);
#else
        m00->FUN_0046de63();
#endif
}

#endif
