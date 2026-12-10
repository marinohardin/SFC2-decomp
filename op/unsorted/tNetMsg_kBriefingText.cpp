#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: layout beyond the vtable is not known.
struct tNetMsg_kBriefingText: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_00859908[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052bde6
const tNetMsg::tMapItem *tNetMsg_kBriefingText::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859908;
}
