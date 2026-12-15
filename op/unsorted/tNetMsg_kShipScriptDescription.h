//	tNetMsg_kShipScriptDescription.h: tNetMsg_kShipScriptDescription, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e714; original file unknown)

#ifndef tNetMsg_kShipScriptDescription_h
#define tNetMsg_kShipScriptDescription_h 1

#include "Tiger/tstring.h"
#include "Source/network/NetMsgClass.h"

// mGetMap is 0x0045c282 (the map at 0x00843890).
// HYPOTHESIS: the field names follow the SDK's tShipScriptDescription; the constructor is
// 0x0045c242.
struct tNetMsg_kShipScriptDescription: public tNetMsg
{
    tNetMsg_kShipScriptDescription();
    virtual const tNetMsg::tMapItem *mGetMap(void) const;
    int fTeamID;
    tString fClassName;
    int fClassType;
    tString fCustomName;
    int fMetaDatabaseID;
};

// HYPOTHESIS: the size the fields above give; the map has not been read.
typedef char tNetMsg_kShipScriptDescription_size_is_0x10_and_two_strings[sizeof(tNetMsg_kShipScriptDescription) == 0x10 + 2 * sizeof(tString) ? 1 : -1];

#endif	// tNetMsg_kShipScriptDescription_h
