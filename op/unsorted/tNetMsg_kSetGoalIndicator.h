//	tNetMsg_kSetGoalIndicator.h: tNetMsg_kSetGoalIndicator, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b0480; original file unknown)

#ifndef tNetMsg_kSetGoalIndicator_h
#define tNetMsg_kSetGoalIndicator_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the fields are the ones 0x0052b327 reads; the map has not been read.
struct tNetMsg_kSetGoalIndicator: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;	// zero when there is no goal
	int fField8;	// -1 when the goal is the map square below
	int fFieldC;
	int fField10;
	int fField14;	// a ship's ID
};

#endif	// tNetMsg_kSetGoalIndicator_h
