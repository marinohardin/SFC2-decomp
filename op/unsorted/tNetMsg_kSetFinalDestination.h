//	tNetMsg_kSetFinalDestination.h: tNetMsg_kSetFinalDestination, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b0470; original file unknown)

#ifndef tNetMsg_kSetFinalDestination_h
#define tNetMsg_kSetFinalDestination_h 1

#include "Tiger/tvectormath.h"
#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the fields are the ones 0x0052b327 reads; the map has not been read.
struct tNetMsg_kSetFinalDestination: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;
	int fField8;	// a ship's ID
	tPoint3 fFieldC;
};

#endif	// tNetMsg_kSetFinalDestination_h
