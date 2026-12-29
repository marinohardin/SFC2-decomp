//	tNetMsg_kSetTeamRelation.h: tNetMsg_kSetTeamRelation, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x007b04c0; original file unknown)

#ifndef tNetMsg_kSetTeamRelation_h
#define tNetMsg_kSetTeamRelation_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: the fields are the ones 0x0052b327 reads; the map has not been read.
struct tNetMsg_kSetTeamRelation: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int fField4;	// two teams
	int fField8;
	int fFieldC;	// their relation
	int fField10;
	float fField14;
};

#endif	// tNetMsg_kSetTeamRelation_h
