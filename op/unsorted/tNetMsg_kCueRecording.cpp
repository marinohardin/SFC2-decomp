#include "unsorted/tNetMsg_kCueRecording.h"

extern char g_0083ee18[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004321e1
const tNetMsg::tMapItem *tNetMsg_kCueRecording::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083ee18;
}
