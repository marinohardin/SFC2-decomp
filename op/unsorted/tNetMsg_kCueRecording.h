//	tNetMsg_kCueRecording.h: tNetMsg_kCueRecording, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079868c; original file unknown)

#ifndef tNetMsg_kCueRecording_h
#define tNetMsg_kCueRecording_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: the fields are from 0x00534fc1, which builds one on its stack; field 4 is the kind
// of script and field 8 its name.
struct tNetMsg_kCueRecording: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;
	tString fField8;
};

#endif	// tNetMsg_kCueRecording_h
