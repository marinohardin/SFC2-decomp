//	tNetMsg_kTeamReady.h: tNetMsg_kTeamReady, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e704; original file unknown)

#ifndef tNetMsg_kTeamReady_h
#define tNetMsg_kTeamReady_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap is 0x0045c23c (the map at 0x00843854).
struct tNetMsg_kTeamReady: public tNetMsg
{
    virtual const tNetMsg::tMapItem *mGetMap(void) const;
    int fTeam;
};

// HYPOTHESIS: the size the field above gives; the map has not been read.
typedef char tNetMsg_kTeamReady_size_is_0x8[sizeof(tNetMsg_kTeamReady) == 0x8 ? 1 : -1];

#endif	// tNetMsg_kTeamReady_h
