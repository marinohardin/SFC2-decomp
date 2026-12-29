#include "unsorted/tNetMsg_kTrackDistanceFromTarget.h"







extern char g_00859948[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052bdfe
const tNetMsg::tMapItem *tNetMsg_kTrackDistanceFromTarget::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859948;
}
