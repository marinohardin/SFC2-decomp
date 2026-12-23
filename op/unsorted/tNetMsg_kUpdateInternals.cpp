#include "unsorted/tNetMsg_kUpdateInternals.h"

extern char g_0083d160[];

// MATCH-ONLY: never called; the unwind code of a local makes VC6 emit the destructor, which the
// header defines inline and claims (0x004197fb).
void fn_004197fb_use()
{
	tNetMsg_kUpdateInternals msg;
	msg.mGetMap();
}

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x00419809
const tNetMsg::tMapItem *tNetMsg_kUpdateInternals::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d160;
}
