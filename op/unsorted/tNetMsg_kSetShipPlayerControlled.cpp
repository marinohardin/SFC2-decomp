#include "unsorted/tNetMsg_kSetShipPlayerControlled.h"







extern char g_00859984[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052be10
const tNetMsg::tMapItem *tNetMsg_kSetShipPlayerControlled::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859984;
}
