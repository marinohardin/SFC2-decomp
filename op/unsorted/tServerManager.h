#if !defined( tServerManager_h )
#define tServerManager_h

#include <string>

#include "Common/Callback.h"
#include "Common/DateAndTime.h"
#include "Common/SmartPtr.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_006cf2d0_object.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: the class of the object held at +0x14 is not known. It is deleted directly
// through its own deleting destructor (0x005d426f), so its destructor is not virtual. That one
// calls 0x0045e63a, the destructor of the campaign record in fn_0045e63a_record.h, so the members
// here are the record's; the destructor is the compiler's own.
class fn_005d426f_object {
public:
    tCampaignInfo m_00;
    tDateAndTime m_168;
    fn_006cf2d0_object m_178;
};

class fn_0045e63a_record;

class tServerManager {
public:
    // HYPOTHESIS: a string and two byte counts (steps done, all steps), as 0x0047e17c copies them
    // and 0x0047d2ec divides them; the names are not known.
    class tServerInitInfo
    {
    public:
        tServerInitInfo( const std::string& name, unsigned char done, unsigned char all );	// 0x005d3c8b

        std::string field_00;
        unsigned char field_10;
        unsigned char field_11;
    };

    // HYPOTHESIS: 0x005d3cc3, given the campaign record to run (0x0045fd54), or 0 (0x0047d5a6, 0x0047f141).
    tServerManager( const fn_0045e63a_record* record );
    virtual ~tServerManager();

    // HYPOTHESIS: members of this class, which 0x0047d5a6 calls on the object it has just built;
    // the last takes the callback that shows how far the start has come.
    void fn_005d428b();
    bool fn_005d449a(); // 0x0047e561 tests al
    bool fn_005d4488(); // HYPOTHESIS: a member; 0x0045e9a4 calls it on this object and tests al
    void fn_005d4523( tCallback<tServerInitInfo>* callback );

    // HYPOTHESIS: the elements are the callbacks taking a tServerInitInfo; only their virtual
    // destructor is used here.
    fn_005717f7_vector field_04;
    fn_005d426f_object* field_14;
    // HYPOTHESIS: the types follow the stores of 0x005d3cc3 (a dword, then two bytes).
    long field_18;
    bool field_1c;
    bool field_1d;
    std::string field_20;
    tCallback<long>* field_30;   // the tMemberCallback<tServerManager,long> 0x005d3cc3 makes
    long field_34;
    tSmartPtr<tRefCount> field_38;   // HYPOTHESIS: the type held is not known
};

#endif
