#ifndef tMetaClientMissionPanelCreator_h
#define tMetaClientMissionPanelCreator_h

#include <string>

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

// Name from the exe's RTTI; 0x1ac bytes (passed to operator new at 0x005ed86e). Only the members
// the destructor destroys are placed. The constructor is 0x005ecf43.
class tMetaClientMissionPanel : public tMetaClientPanel
{
public:
    tMetaClientMissionPanel();
    virtual ~tMetaClientMissionPanel();

protected:
    int8u field_d8[0xdc - 0xd8];
    // HYPOTHESIS: std::string, from the 16-byte stride and the destructor 0x005f762d.
    std::string field_dc[7];
    int8u field_14c[0x158 - 0x14c];
    nSwitch::tAddress field_158;
    int8u field_1a0[0x1a8 - 0x1a0];
    // HYPOTHESIS: the pointee; only its tRefCount at +0xc is seen.
    tSmartPtr<nSwitch::tAddress> field_1a8;
};

typedef char tMetaClientMissionPanel_size_is_0x1ac[sizeof(tMetaClientMissionPanel) == 0x1ac ? 1 : -1];

class tMetaClientMissionPanelCreator : public tMetaClientCreator {
public:
    tMetaClientMissionPanelCreator();
    virtual ~tMetaClientMissionPanelCreator();
    virtual void vfunction3();
};

#endif
