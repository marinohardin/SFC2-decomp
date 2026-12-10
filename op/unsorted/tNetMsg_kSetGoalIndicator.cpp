#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: layout beyond the vtable is not known.
struct tNetMsg_kSetGoalIndicator: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_0085996c[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052be0a
const tNetMsg::tMapItem *tNetMsg_kSetGoalIndicator::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0085996c;
}
