//	tNetMsg_kCreateSeekerAtPoint.h: tNetMsg_kCreateSeekerAtPoint, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x00797174; original file unknown)

#ifndef tNetMsg_kCreateSeekerAtPoint_h
#define tNetMsg_kCreateSeekerAtPoint_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

// mGetMap (0x004197c5) returns the map at 0x0083d0cc, whose entries are (size, offset):
// 4@4, 4@8, 1@12, 1@13, 4@16, 1@20, 12@21. The point at +0x15 is not aligned, so the message is
// packed. HYPOTHESIS: the types, from what 0x0041eeaf stores into them.
#pragma pack(push, 1)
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
#pragma pack(pop)

// The map ends at 0x21, and the packing leaves no padding.
typedef char tNetMsg_kCreateSeekerAtPoint_size_is_0x21[sizeof(tNetMsg_kCreateSeekerAtPoint) == 0x21 ? 1 : -1];

#endif	// tNetMsg_kCreateSeekerAtPoint_h
