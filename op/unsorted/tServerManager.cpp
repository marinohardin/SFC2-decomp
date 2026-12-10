// Unit:      unsorted/tServerManager.cpp
// Functions: 0x005d41c8 to 0x005d41e4, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the class of the object held at +0x14 is not known. It is deleted directly
// through its own deleting destructor (0x005d426f), so its destructor is not virtual.
class fn_005d426f_object {
public:
    ~fn_005d426f_object();
};

class tServerManager {
public:
    class tServerInitInfo;

    virtual ~tServerManager();

    // HYPOTHESIS: the elements are the callbacks taking a tServerInitInfo; only their virtual
    // destructor is used here.
    fn_005717f7_vector field_04;
    fn_005d426f_object* field_14;
    char field_18[8];
    std::string field_20;
    char field_30[8];
    tSmartPtr<tRefCount> field_38;   // HYPOTHESIS: the type held is not known
};

// FUNCTION: STARFLEETOP 0x005d41c8
// FUNCTION: STARFLEETOP 0x005d41e4
tServerManager::~tServerManager()
{
    delete field_14;
    field_14 = 0;

    for (void** it = field_04.m_first; it != field_04.m_last; ++it)
        delete (tCallback<tServerInitInfo>*)*it;
    ((std::vector<void*>*)&field_04)->clear();
}
