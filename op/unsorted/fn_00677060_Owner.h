//	fn_00677060_Owner.h: the class of 0x00677060, 0x00677380 and 0x006773e0.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00677060_Owner_h
#define fn_00677060_Owner_h 1

#include <vector>

// HYPOTHESIS: owning class unknown; this+0x170 is a vector of pointers, as tCastMgr holds there.
class fn_00677060_Owner
{
public:
    char pad[0x170];
    std::vector<void *> field_170;
    void* fn_00677060(unsigned int index);
    int fn_00677380(unsigned int index);
    void fn_006773e0(unsigned int index);
};

#endif	// fn_00677060_Owner_h
