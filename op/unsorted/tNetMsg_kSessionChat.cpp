#include "unsorted/tNetMsg_kSessionChat.h"

extern char g_0083efc4[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00433b7d
const tNetMsg::tMapItem *tNetMsg_kSessionChat::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083efc4;
}
