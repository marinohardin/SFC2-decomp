//	tNetMsg_kSetTurningAndFiringSpeed.h: tNetMsg_kSetTurningAndFiringSpeed, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e6c0; original file unknown)

#ifndef tNetMsg_kSetTurningAndFiringSpeed_h
#define tNetMsg_kSetTurningAndFiringSpeed_h 1

#include "Source/network/NetMsgClass.h"

// mGetMap (0x00459a06) returns the map at 0x00843050. HYPOTHESIS: the fields and the size are
// not known yet; the map's (size, offset) entries decide them, so none is declared and no size
// is checked.
struct tNetMsg_kSetTurningAndFiringSpeed: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif	// tNetMsg_kSetTurningAndFiringSpeed_h
