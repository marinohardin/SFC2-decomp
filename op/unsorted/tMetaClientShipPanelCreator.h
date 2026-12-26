#ifndef tMetaClientShipPanelCreator_h
#define tMetaClientShipPanelCreator_h

#include <vector>

#include "Common/Database/DatabaseID.h"
#include "Common/Object.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/fn_00556ab0_Member.h"
#include "unsorted/fn_005f3c4f_tree.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

class c_00468677_source;
class tAuctionItem;
struct c_0046aa10_message;

// Name from the exe's RTTI; 0x1cc bytes (the creator's operator new). The constructor is 0x005f1d27.
// The members are placed from the destructor (0x005f1f46), which destroys each that needs it.
class tMetaClientShipPanel : public tMetaClientPanel
{
public:
    tMetaClientShipPanel();
    virtual ~tMetaClientShipPanel();
    virtual bool fn_slot3(void);
    virtual void fn_slot4(void);
    // HYPOTHESIS: the argument is never read; only the four bytes it pops show it.
    void fn_005f2a58(long unused);
    void fn_005f2736();
    // Called by the panel's callbacks for a changed character (0x005f1a86) and for the answer to a
    // bid (0x005f18dc); both take the lock at +0xb8, and the second calls 0x005f2ea0.
    // HYPOTHESIS: the parameters' types, from the values 0x005f18dc passes.
    void fn_005f395e();
    void fn_005f3afb(const tAuctionItem* item, int result);
    // The exe's vtable holds this in slot 14, which tMetaClientPanel.h declares with eight longs. The
    // bytes are exact only with one 0x20-byte message passed by value, so it is no override of that
    // declaration yet.
    // HYPOTHESIS: the message's type, by its size and members.
    void fn_005f27ad(c_0046aa10_message msg);
    // Slot 15 (0x005f289f).
    virtual void fn_slot15(void);
    // Slot 18 (0x005f2356).
    virtual void fn_slot18(void);

protected:
    void fn_005f294e();
    // HYPOTHESIS: the parameters' types, from the values 0x005f27ad passes; only the low byte of the
    // first one's result is read.
    bool fn_005f2a9e(long control);
    void fn_005f2c39(long column);
    void fn_005f2ea0();

    // HYPOTHESIS: the pointees; only their tRefCount at +0xc is seen.
    tSmartPtr<nSwitch::tAddress> field_d8;
    tSmartPtr<nSwitch::tAddress> field_dc;
#ifdef tMetaClientShipPanel_field_e0_bytes
    // MATCH-ONLY: Source/MetaClient/MetaClientShip/MetaClientShipPanel.cpp casts the bytes itself.
    int8u field_e0[sizeof(fn_004d2636_object)];
#else
    fn_004d2636_object field_e0;
#endif
    // Names from the validate() strings of 0x005f2356.
    // HYPOTHESIS: the pointees, as 0x004d3446 returns them.
    c_00468677_source* fBidListBox_Class;
    c_00468677_source* fBidListBox_BPV;
    c_00468677_source* fBidListBox_CurBid;
    c_00468677_source* fBidListBox_YourBid;
    c_00468677_source* fBidListBox_Closing;
    // HYPOTHESIS: the pointees; only a virtual destructor in slot 0 is seen.
    tObject* field_158;
    tObject* field_15c;
    // HYPOTHESIS: longs, as 0x004d3306 takes them.
    long field_160;
    long field_164;
    fn_00556ab0_Member field_168;
    // HYPOTHESIS: the wrapped class, from 0x005f437f, which ends its object with 0x00556ab0.
    tSingleAccessWrapper<fn_00556ab0_Member> field_17c;
    std::vector<nDatabase::tID> field_194;
    fn_005f3c4f_tree field_1a4;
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
