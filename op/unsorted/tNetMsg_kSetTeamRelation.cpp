#include "unsorted/tNetMsg_kSetTeamRelation.h"







extern char g_00859924[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052bdf2
const tNetMsg::tMapItem *tNetMsg_kSetTeamRelation::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859924;
}
