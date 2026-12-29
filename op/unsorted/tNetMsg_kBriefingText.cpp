#include "unsorted/tNetMsg_kBriefingText.h"







extern char g_00859908[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052bde6
const tNetMsg::tMapItem *tNetMsg_kBriefingText::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859908;
}
