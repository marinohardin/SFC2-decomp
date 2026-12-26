#include "unsorted/tNetMsg_kReadyToStart.h"

extern const tNetMsg::tMapItem g_008430b4[];

// FUNCTION: STARFLEETOP 0x00459a30
const tNetMsg::tMapItem *tNetMsg_kReadyToStart::mGetMap(void) const
{
	return g_008430b4;
}
