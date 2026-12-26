#ifndef tMetaClientChatPanelCreator_h
#define tMetaClientChatPanelCreator_h

#include <string>

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

class tListBox_Base;
class tMetaClientChatCtlrC;
class tVisObject;
struct c_0046aa10_message;
namespace nSwitch { class tAsyncProcedure; }

// Name from the exe's RTTI. The constructor is 0x005fc090, the destructor 0x005fc1d1; 0xfc bytes
// is the operator new argument in 0x005fc8e2.
class tMetaClientChatPanel : public tMetaClientPanel
{
public:
    tMetaClientChatPanel();
    virtual ~tMetaClientChatPanel();
    virtual bool fn_slot3(void);
    virtual void fn_slot4(void);
    virtual void fn_slot15( void );
    virtual void fn_slot18( void );
    // HYPOTHESIS: the parameter follows tMessengerRelayS's 0x005cf1af.
    void fn_005fc7c3( nSwitch::tAsyncProcedure** result );
    void fn_005fc46f();
    // Slot 14, which takes the message by value; tMetaClientPanel.h declares the slot with eight words,
    // so this is not declared as its override.
    void fn_005fc4d3( c_0046aa10_message msg );
    // HYPOTHESIS: the parameters: 0x005fc618 passes the string of a queued value and its word at +0x10.
    void fn_005fc6e1( const std::string& text, int value );

protected:
    // +0xd8: deleted by the destructor under the relay's lock.
    // The constructor allocates its 0x190 bytes, tMetaClientChatCtlrC's size.
    tMetaClientChatCtlrC*   field_d8;
    // HYPOTHESIS: 0 or 1, which of the two chats 0x005fc307 shows; the constructor clears it.
    int32u              field_dc;
    // The control "MetaChat" of the group "MetaChatBar" (0x005fc307); the constructor clears it.
    tVisObject*         field_e0;
    // The list box with the id 0x10c00 (0x005fc307).
    tListBox_Base*      field_e4;
    // +0xe8: HYPOTHESIS: the name; its destructor is std::string's.
    std::string         field_e8;
    // +0xf8: the value of the setting "ServerSetup/Clients/ChatClient".
    long                field_f8;
};

typedef char tMetaClientChatPanel_size_is_0xfc[sizeof(tMetaClientChatPanel) == 0xfc ? 1 : -1];

// HYPOTHESIS: derives from tMetaClientCreator: it is 0x44 bytes and its users call the inherited
// function at 0x00607460 on it (0x006085bf).
class tMetaClientChatPanelCreator : public tMetaClientCreator {
public:
    tMetaClientChatPanelCreator();
    virtual ~tMetaClientChatPanelCreator();
    virtual void vfunction3();
};

#endif
