#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetMsg_kCreateSeekerAtPoint.h"
#include "unsorted/tNetMsg_kEnableShipModeChange.h"

extern char g_0083d0ac[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197bf
const tNetMsg::tMapItem *tNetMsg_kCreateSeeker::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d0ac;
}

extern char g_0083d0cc[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197c5
const tNetMsg::tMapItem *tNetMsg_kCreateSeekerAtPoint::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d0cc;
}

extern char g_0083d0ec[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197cb
const tNetMsg::tMapItem *tNetMsg_kEnableShipModeChange::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d0ec;
}
