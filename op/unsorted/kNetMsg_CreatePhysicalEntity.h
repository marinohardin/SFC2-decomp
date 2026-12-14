//	kNetMsg_CreatePhysicalEntity.h: kNetMsg_CreatePhysicalEntity, the message that creates a
//	physical entity on the other machines.
// Evidence:  class (RTTI: base tNetMsg; original file unknown)

#ifndef kNetMsg_CreatePhysicalEntity_h
#define kNetMsg_CreatePhysicalEntity_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"

// The vtable is at 0x0079e6e0 (mGetMap 0x0045b267, then tNetMsg's two stream functions). The
// fields are read from the message's map at 0x008437b8, whose entries are (size, offset):
// 4@4, 4@8, 12@12. The senders 0x0060e9fa to 0x0060f17f build the message on the stack: +0x4
// from tEntityMgr::mGetNextHostID, +0x8 a kind (8, 9, 10, ...), +0xc the 12 bytes 0x0060f2d9
// returns.
// HYPOTHESIS: the 12 bytes at +0xc are a tPoint3 (copied as three dwords, never read as floats
// here).
struct kNetMsg_CreatePhysicalEntity: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	long field_0x4;
	long field_0x8;
	tPoint3 field_0xc;
};

// The map ends at 0xc + 12, the object's size.
typedef char kNetMsg_CreatePhysicalEntity_size_is_0x18[sizeof(kNetMsg_CreatePhysicalEntity) == 0x18 ? 1 : -1];

#endif	// kNetMsg_CreatePhysicalEntity_h
