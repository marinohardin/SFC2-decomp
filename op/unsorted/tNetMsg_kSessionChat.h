//	tNetMsg_kSessionChat.h: tNetMsg_kSessionChat, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007986cc; original file unknown)

#ifndef tNetMsg_kSessionChat_h
#define tNetMsg_kSessionChat_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: the field types are from the stores in 0x004338f8, which builds one on its stack;
// field 4 is the sender's id and field 0xc the text.
struct tNetMsg_kSessionChat: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;
	char fField8;
	tString fFieldC;
	int fField34;
};

#endif	// tNetMsg_kSessionChat_h
