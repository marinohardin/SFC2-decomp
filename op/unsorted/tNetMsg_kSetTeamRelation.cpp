#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: layout beyond the vtable is not known.
struct tNetMsg_kSetTeamRelation: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_00859924[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052bdf2
const tNetMsg::tMapItem *tNetMsg_kSetTeamRelation::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859924;
}
