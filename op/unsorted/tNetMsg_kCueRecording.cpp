#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: only the map override is declared; the message's fields are not known.
struct tNetMsg_kCueRecording: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_0083ee18[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004321e1
const tNetMsg::tMapItem *tNetMsg_kCueRecording::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083ee18;
}
