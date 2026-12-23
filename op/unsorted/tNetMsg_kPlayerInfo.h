#ifndef TNETMSG_KPLAYERINFO_H
#define TNETMSG_KPLAYERINFO_H

#include "Source/network/NetMsgClass.h"

// RTTI names the class (parent tNetMsg, vtable 0x007986ac); slot 0 (0x00433857) returns its
// map (0x0083ef58), slots 1 and 2 are tNetMsg's. 0x00433685 and 0x004733f4 send
// one. The map's entries are (size, offset): 4@0x4 to 4@0x18, 1@0x1c, 4@0x20 to 4@0x2c, 1@0x30,
// 4@0x34. The fields mirror c_0043127f_node's (0x00433685); their types are HYPOTHESIS.
struct tNetMsg_kPlayerInfo: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;
	int fField8;
	int fFieldC;
	int fField10;
	int fField14;
	int fField18;
	unsigned char fField1C;
	int fField20;
	int fField24;
	int fField28;
	int fField2C;
	unsigned char fField30;
	int fField34;
};

// The map ends at 0x38, the object's size.
typedef char tNetMsg_kPlayerInfo_size_is_0x38[sizeof(tNetMsg_kPlayerInfo) == 0x38 ? 1 : -1];

#endif
