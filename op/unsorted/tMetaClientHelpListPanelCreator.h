#ifndef tMetaClientHelpListPanelCreator_h
#define tMetaClientHelpListPanelCreator_h

#include "Common/Object.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

namespace nSwitch { class tAsyncProcedure; }

// The class name is the exe's RTTI; the constructor is at 0x006052b6, the destructor at
// 0x006053ac and the 0x160 size is the operator new argument of the creator's slot 3.
// HYPOTHESIS: derives from tMetaClientPanel, whose destructor its destructor calls last.
// The destructor also destroys the members at +0xd8 (destructor 0x004d2636) and +0x144 (an
// unnamed class: 0x006060ba, then a tOptex at +4).
class tMetaClientHelpListPanel : public tMetaClientPanel
{
public:
    tMetaClientHelpListPanel();
    virtual ~tMetaClientHelpListPanel();

    // Slot 4 (0x00605466).
    virtual void fn_slot4( void );
    // HYPOTHESIS: the argument's type, from the callback slot 4 passes.
    void fn_00605508( nSwitch::tAsyncProcedure** result );

protected:
    int8u field_d8[0x140 - 0xd8];
    // HYPOTHESIS: the pointees; only a virtual destructor in slot 0 is seen.
    tObject* field_140;
    int8u field_144[0x15c - 0x144];
    tObject* field_15c;
};

typedef char tMetaClientHelpListPanel_size_is_0x160[sizeof(tMetaClientHelpListPanel) == 0x160 ? 1 : -1];

// HYPOTHESIS: derives from tMetaClientCreator: it is 0x44 bytes and its users call the inherited
// function at 0x00607460 on it (0x006085bf).
class tMetaClientHelpListPanelCreator : public tMetaClientCreator {
public:
    tMetaClientHelpListPanelCreator();
    virtual ~tMetaClientHelpListPanelCreator();
    virtual void vfunction3();
};

#endif
