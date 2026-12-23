//	tNetMsg_kTractorChangeMessage.h: tNetMsg_kTractorChangeMessage, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x00796d44; original file unknown)

#ifndef tNetMsg_kTractorChangeMessage_h
#define tNetMsg_kTractorChangeMessage_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the target's ID and whether the beam goes on (1) or off; the map at 0x004139c4
// lists fID only. fValue is passed on to the target (0x00413614).
struct tNetMsg_kTractorChangeMessage: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fID; bool fOn; bool fValue;
	bool field_0xa;	// HYPOTHESIS: set when the target refuses the beam (0x004546f0)
};

#endif	// tNetMsg_kTractorChangeMessage_h
