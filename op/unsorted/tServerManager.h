#if !defined( tServerManager_h )
#define tServerManager_h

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
    // HYPOTHESIS: a string and two flags, as the copy constructor at 0x0047e17c copies them; the
    // names are not known.
    class tServerInitInfo
    {
    public:
        std::string field_00;
        bool field_10;
        bool field_11;
    };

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

#endif
