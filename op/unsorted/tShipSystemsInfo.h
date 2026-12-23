//	tShipSystemsInfo: the SDK's ship-system event message.
//	Evidence:  SDK header (scriptstructs.h)

#ifndef tShipSystemsInfo_h
#define tShipSystemsInfo_h 1

#include "Tiger/tstring.h"
#include "Source/network/NetMsgClass.h"

#include "unsorted/SharedEnums.h"
// iNotifyEvents and eTeamID are declared in unsorted/SharedEnums.h.

struct tShipSystemsInfo : public tNetMsg
{
public:
	iNotifyEvents	fAction;
	int32			fShipEntityID;
	eTeamID			fTeam;

	int32			fGridX;
	int32			fGridY;

	int32			fInt32[5];
	float			fFloat[5];
	tString			fText;
	const char*		fTextPtr;

public:
	virtual	const tNetMsg::tMapItem *mGetMap(void) const;
};

#endif // tShipSystemsInfo_h
