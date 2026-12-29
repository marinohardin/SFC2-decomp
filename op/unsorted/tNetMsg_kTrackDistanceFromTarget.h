//	tNetMsg_kTrackDistanceFromTarget.h: tNetMsg_kTrackDistanceFromTarget, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b0460; original file unknown)

#ifndef tNetMsg_kTrackDistanceFromTarget_h
#define tNetMsg_kTrackDistanceFromTarget_h 1

#include "Tiger/tvectormath.h"
#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the fields are the ones 0x0052b327 reads; the map has not been read.
struct tNetMsg_kTrackDistanceFromTarget: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;
	float fField8;	// the point's signed radius
	int fFieldC;	// a ship's ID
	tPoint3 fField10;
};

#endif	// tNetMsg_kTrackDistanceFromTarget_h
