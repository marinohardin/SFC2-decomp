#include "unsorted/tNetMsg_kSetGoalIndicator.h"







extern char g_0085996c[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052be0a
const tNetMsg::tMapItem *tNetMsg_kSetGoalIndicator::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0085996c;
}
