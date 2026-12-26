// tPatch.h: the object 0x005da317 constructs, shared by fn_005D6000.cpp and fn_005DA317.cpp.
// Evidence:  class (RTTI: tMemberCallback<tPatch, unsigned long>; original file unknown)

#ifndef tPatch_h
#define tPatch_h 1

#include <string>

#include "Common/Callback.h"
#include "Common/Timer/Timer.h"

// HYPOTHESIS: the class is named by the RTTI of its callback, tMemberCallback<tPatch, unsigned
// long> (0x007b4bf0); the member names are not recovered. fn_005da4a8_Object is this class under
// the name its other members were claimed with.
class tPatch
{
public:
    tPatch(const std::string& param_1);

    bool field_00;
    bool field_01;
    bool field_02;
    std::string field_04;
    std::string field_14;
    int field_24;
    std::string field_28;
    unsigned long field_38;
    tTimer* field_3c;
    tCallback<unsigned long>* field_40;
};

#endif	// tPatch_h
