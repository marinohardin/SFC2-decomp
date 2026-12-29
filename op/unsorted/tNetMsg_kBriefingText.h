//	tNetMsg_kBriefingText.h: tNetMsg_kBriefingText, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b04a0; original file unknown)

#ifndef tNetMsg_kBriefingText_h
#define tNetMsg_kBriefingText_h 1

#include "Tiger/tstring.h"
#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the field is the one 0x0052b327 reads; the map has not been read.
struct tNetMsg_kBriefingText: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	tString fField4;
};

#endif	// tNetMsg_kBriefingText_h
