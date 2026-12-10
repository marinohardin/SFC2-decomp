#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: layout beyond the vtable is not known.
struct tNetMsg_kDisplayInGameMessage: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_008598f8[];

// HYPOTHESIS: the first virtual is the SDK's mGetMap, returning the class's static map; its fields are not known.
// FUNCTION: STARFLEETOP 0x0052bde0
const tNetMsg::tMapItem *tNetMsg_kDisplayInGameMessage::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_008598f8;
}
