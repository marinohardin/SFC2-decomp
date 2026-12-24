#if !defined( tFighterSpecMgr_h )
#define tFighterSpecMgr_h

#include <string>
#include <vector>

#include "Common/Object.h"
#include "unsorted/fn_00402cf9_Vec.h"

class tFighterSpecMgr
{
public:
    tFighterSpecMgr();
    virtual ~tFighterSpecMgr();
    void fn_00401ff6();

    long m04;
    long m08;
    // HYPOTHESIS: an owned object with a virtual destructor; tObject stands in.
    tObject *m0c;
    // HYPOTHESIS: +0x10 and +0x28 are std::vectors; the element type at +0x10 is unknown.
    fn_00402cf9_Vec m10;
    long m20;
    long m24;
    std::vector<std::string> m28;
};

#endif
