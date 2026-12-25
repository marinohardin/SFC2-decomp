#ifndef tMetaClientHelpListPanelCreator_h
#define tMetaClientHelpListPanelCreator_h

#include "Common/Object.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

namespace nSwitch { class tAsyncProcedure; }

// The pointee of +0x13c. Its class is not recovered: only the call through slot 50 (+0xc8) is seen.
// HYPOTHESIS: a placeholder declaring the slots up to that one, vfunction1 being slot 0.
class fn_00605794_target {
public:
    virtual void vfunction1(); virtual void vfunction2(); virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
    virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8(); virtual void vfunction9(); virtual void vfunction10();
    virtual void vfunction11(); virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15();
    virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20();
    virtual void vfunction21(); virtual void vfunction22(); virtual void vfunction23(); virtual void vfunction24(); virtual void vfunction25();
    virtual void vfunction26(); virtual void vfunction27(); virtual void vfunction28(); virtual void vfunction29(); virtual void vfunction30();
    virtual void vfunction31(); virtual void vfunction32(); virtual void vfunction33(); virtual void vfunction34(); virtual void vfunction35();
    virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38(); virtual void vfunction39(); virtual void vfunction40();
    virtual void vfunction41(); virtual void vfunction42(); virtual void vfunction43(); virtual void vfunction44(); virtual void vfunction45();
    virtual void vfunction46(); virtual void vfunction47(); virtual void vfunction48(); virtual void vfunction49(); virtual void vfunction50();
    virtual void vfunction51();
};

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
    // Slot 14 (0x006057df).
    virtual void fn_slot14( long, long, long, long, long, long, long, long );
    // HYPOTHESIS: the argument's type, from the word slot 14 passes on.
    void fn_00605988( long param_1 );
    // Slot 19 (0x00605794).
    virtual void fn_slot19( void );

protected:
    int8u field_d8[0x13c - 0xd8];
    fn_00605794_target* field_13c;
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
