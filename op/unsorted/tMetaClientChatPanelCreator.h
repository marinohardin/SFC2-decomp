#ifndef tMetaClientChatPanelCreator_h
#define tMetaClientChatPanelCreator_h

#include <string>

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

class tClientChatData;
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
    // HYPOTHESIS: the parameter follows tMessengerRelayS's 0x005cf1af.
    void fn_005fc7c3( nSwitch::tAsyncProcedure** result );
    void fn_005fc46f();

protected:
    // +0xd8: deleted by the destructor under the relay's lock.
    // HYPOTHESIS: the type; the destructor only shows a virtual destructor in slot 0.
    tClientChatData*    field_d8;
    // +0xdc: not recovered.
    int8u               field_dc[0xe8 - 0xdc];
    // +0xe8: HYPOTHESIS: the name; its destructor is std::string's.
    std::string         field_e8;
    // +0xf8: not recovered.
    int32u              field_f8;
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
