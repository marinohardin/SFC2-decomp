//	tNetMsg_kTeamScriptDescription.h: tNetMsg_kTeamScriptDescription, a network message.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e6f4; original file unknown)

#ifndef tNetMsg_kTeamScriptDescription_h
#define tNetMsg_kTeamScriptDescription_h 1

#include "Tiger/tbasic.h"
#include "Source/network/NetMsgClass.h"

// mGetMap is 0x0045ba15 (the map at 0x00843818).
// HYPOTHESIS: the field names follow the SDK's tTeamScriptDescription, whose order the stores
// at 0x0060cb1b follow.
struct tNetMsg_kTeamScriptDescription: public tNetMsg
{
    virtual const tNetMsg::tMapItem *mGetMap(void) const;
    int fTeam;
    int fRace;
    iTruth fHumanControlled;
    int fTeamActorID;
    int fTeamTag;
};

// HYPOTHESIS: the size the fields above give; the map has not been read.
typedef char tNetMsg_kTeamScriptDescription_size_is_0x18[sizeof(tNetMsg_kTeamScriptDescription) == 0x18 ? 1 : -1];

#endif	// tNetMsg_kTeamScriptDescription_h
