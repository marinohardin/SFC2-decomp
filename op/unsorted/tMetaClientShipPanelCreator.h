#ifndef tMetaClientShipPanelCreator_h
#define tMetaClientShipPanelCreator_h

#include <vector>

#include "Common/Database/DatabaseID.h"
#include "Common/Object.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

// Name from the exe's RTTI; 0x1cc bytes (the creator's operator new). The constructor is 0x005f1d27.
// Only the members the destructor's rebuilt part uses are placed. The padding also holds members the
// original destroys: the object at +0xe0 (destructor 0x004d2636), and others at +0x168 (0x00556ab0),
// +0x17c (0x005f437f, then a tOptex at +0x180) and +0x1a4 (0x005f3c4f), whose classes are not declared.
class tMetaClientShipPanel : public tMetaClientPanel
{
public:
    tMetaClientShipPanel();
    virtual ~tMetaClientShipPanel();
    virtual void fn_slot4(void);
    // HYPOTHESIS: the argument is never read; only the four bytes it pops show it.
    void fn_005f2a58(long unused);
    void fn_005f2736();

protected:
    void fn_005f294e();

    // HYPOTHESIS: the pointees; only their tRefCount at +0xc is seen.
    tSmartPtr<nSwitch::tAddress> field_d8;
    tSmartPtr<nSwitch::tAddress> field_dc;
    int8u field_e0[0x158 - 0xe0];
    // HYPOTHESIS: the pointees; only a virtual destructor in slot 0 is seen.
    tObject* field_158;
    tObject* field_15c;
    // HYPOTHESIS: longs, as 0x004d3306 takes them.
    long field_160;
    long field_164;
    int8u field_168[0x194 - 0x168];
    std::vector<nDatabase::tID> field_194;
    int8u field_1a4[0x1b8 - 0x1a4];
    nDatabase::tID field_1b8;
    int8u field_1c0[0x1cc - 0x1b8 - sizeof(nDatabase::tID)];
};

typedef char tMetaClientShipPanel_size_is_0x1cc[sizeof(tMetaClientShipPanel) == 0x1cc ? 1 : -1];

class tMetaClientShipPanelCreator : public tMetaClientCreator {
public:
    tMetaClientShipPanelCreator();
    virtual ~tMetaClientShipPanelCreator();
    virtual void vfunction3();
};

#endif
