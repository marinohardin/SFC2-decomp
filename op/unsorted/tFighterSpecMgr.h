#if !defined( tFighterSpecMgr_h )
#define tFighterSpecMgr_h

#include <string>
#include <vector>

class tFighterSpecMgr
{
public:
    tFighterSpecMgr();
    virtual ~tFighterSpecMgr();
    bool fn_00401ff6();
    void fn_00402501(std::string& s);

    long m04;
    long m08;
    long m0c;
    // HYPOTHESIS: +0x10 and +0x28 are std::vectors; element types unknown.
    std::vector<long> m10;
    long m20;
    long m24;
    std::vector<long> m28;
};

#endif
