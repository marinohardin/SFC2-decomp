//	tNetMsg_kCreateSeekerAtPoint.h: tNetMsg_kCreateSeekerAtPoint, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x00797174; original file unknown)

#ifndef tNetMsg_kCreateSeekerAtPoint_h
#define tNetMsg_kCreateSeekerAtPoint_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

// mGetMap (0x004197c5) returns the map at 0x0083d0cc, whose entries are (size, offset):
// 4@4, 4@8, 1@12, 1@13, 4@16, 1@20, 12@21. The point at +0x15 is not aligned: tPoint3 is a packed
// type. HYPOTHESIS: the types, from what 0x0041eeaf stores into them.
struct tNetMsg_kCreateSeekerAtPoint: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField04;
	int fField08;
	unsigned char fField0c;
	char fField0d;
	char fPad0e[2];
	int fField10;
	char fField14;
	tPoint3 fPoint;
};

// The map ends at 0x21; 0x00418430 keeps the message in 0x24 bytes.
typedef char tNetMsg_kCreateSeekerAtPoint_size_is_0x24[sizeof(tNetMsg_kCreateSeekerAtPoint) == 0x24 ? 1 : -1];

#endif	// tNetMsg_kCreateSeekerAtPoint_h
