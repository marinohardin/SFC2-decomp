#ifndef tMetaClientHelpListPanelCreator_h
#define tMetaClientHelpListPanelCreator_h

#include <string>

#include "Common/Callback.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"
#ifdef TMETACLIENTHELPLISTPANEL_LOCKED_POINTER
#include "unsorted/tObject_00583828.h"
#endif
#ifdef TMETACLIENTHELPLISTPANEL_WITH_TOPICS
class tHelpTopic;
class tMetaClientNewsPanel;
#endif

namespace nSwitch { class tAsyncProcedure; }

class fn_006060eb_object;
class tHelpSettings;
class tListBox_Base;

// The class name is the exe's RTTI; the constructor is at 0x006052b6, the destructor at
// 0x006053ac and the 0x160 size is the operator new argument of the creator's slot 3.
// HYPOTHESIS: derives from tMetaClientPanel, whose destructor its destructor calls last.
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
#ifdef TMETACLIENTHELPLISTPANEL_WITH_TOPICS	// MATCH-ONLY: set by the unit that calls it; unsorted/tPanelMgr.h brings this header into many others
    // HYPOTHESIS: of this class, and the argument's type: 0x00605988 calls it on itself with the
    // value the map of topics holds.
    void fn_00605a2e( tHelpTopic* topic );
    // HYPOTHESIS: of this class, no result, and the string's name: 0x00605a2e calls it on itself
    // with the news panel and an empty string.
    void fn_00605bf1( tMetaClientNewsPanel* panel, const std::string& text );
#endif
    // Slot 18 (0x0060556c).
    virtual void fn_slot18( void );
    // HYPOTHESIS: lists a topic by the string at its +0x4; param_2 is a colour key and param_3
    // the topic's key, from the values slot 18 passes.
    void fn_00605900( const std::string& param_1, long param_2, int32u param_3 );
    // Slot 19 (0x00605794).
    virtual void fn_slot19( void );
    // HYPOTHESIS: a member of this class (0x00605c6b), called on the relay of the help list's
    // empire procedure.
    void fn_00605c6b( long param_1, const std::string& param_2 );

protected:
    fn_004d2636_object field_d8;
    // HYPOTHESIS: a list box; the slots called on it are those of tListBox_Base.
    tListBox_Base* field_13c;
    // HYPOTHESIS: the settings that hand slot 18 its two lists of topics.
    tHelpSettings* field_140;
    // HYPOTHESIS: the guarded map of topics by key; 0x006060ba is its Delete.
#ifdef TMETACLIENTHELPLISTPANEL_LOCKED_POINTER	// MATCH-ONLY: set by the constructor's unit, to name the wrapper's constructor (0x00583828) as it is claimed
    tObject_00583828 field_144;
#else
    tSingleAccessWrapper< fn_006060eb_object > field_144;
#endif
    // HYPOTHESIS: the callback slot 18 hands to each live topic.
    tCallback<long>* field_15c;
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
