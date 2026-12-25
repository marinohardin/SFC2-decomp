//	tNetMsg_kSetTurningAndFiringSpeed.h: tNetMsg_kSetTurningAndFiringSpeed, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e6c0; original file unknown)

#ifndef tNetMsg_kSetTurningAndFiringSpeed_h
#define tNetMsg_kSetTurningAndFiringSpeed_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a06) returns the map at 0x00843050, whose entries are (size, offset):
// 4@4, 4@8. Both are floats: 0x004bb3b3 stores them from the FPU and adds 0.1 to them.
struct tNetMsg_kSetTurningAndFiringSpeed: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	float field_0x4;
	float field_0x8;
};

// The map ends at 0xc; the next 4-byte boundary is the object's size.
typedef char tNetMsg_kSetTurningAndFiringSpeed_size_is_0xc[sizeof(tNetMsg_kSetTurningAndFiringSpeed) == 0xc ? 1 : -1];

#endif	// tNetMsg_kSetTurningAndFiringSpeed_h
