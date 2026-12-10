#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: layout beyond the vtable is not known.
struct tNetMsg_kAICalculation: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_00859020[];

// HYPOTHESIS: the first virtual is the SDK's mGetMap, returning the class's static map; its fields are not known.
// FUNCTION: STARFLEETOP 0x0051d87e
const tNetMsg::tMapItem *tNetMsg_kAICalculation::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859020;
}
