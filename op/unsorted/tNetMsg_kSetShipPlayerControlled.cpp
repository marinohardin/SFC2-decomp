#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: layout beyond the vtable is not known.
struct tNetMsg_kSetShipPlayerControlled: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_00859984[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0052be10
const tNetMsg::tMapItem *tNetMsg_kSetShipPlayerControlled::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_00859984;
}
