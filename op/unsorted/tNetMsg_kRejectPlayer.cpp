#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: only the map override is declared; the message's fields are not known.
struct tNetMsg_kRejectPlayer: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

extern char g_0083ef90[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x0043385d
const tNetMsg::tMapItem *tNetMsg_kRejectPlayer::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083ef90;
}
