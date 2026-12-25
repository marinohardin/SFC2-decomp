//	tShipInGame.h: tShipInGame, the struct the scripts and the game pass ships in.
// Evidence:  the SDK's headers (original file unknown)

#ifndef tShipInGame_h
#define tShipInGame_h 1

#include "Tiger/tbasic.h"
#include "Common/DynamicAllocator.h"

#include "unsorted/SharedEnums.h"

enum eShipOptions
{
	kNoShipOptions = 0
};
enum
{
	kNoAllocatorID = -2
};
enum
{
	kStartPosition_Specified = 0x14
};
typedef int32 iMapPosition;

struct tShipInGame
{
public:
	tShipInGame();

	const char*		fClassName;
	const char*		fCustomName;
	eClassTypes		fClassType;
	int32			fShipBPV;
	int32			fStartX;
	int32			fStartY;
	int32			fEndX;
	int32			fEndY;
	eTeamID			fTeam;
	int32			fScriptCallbackID;
	int32			fShadowShipID;
	iTruth			fCreateShadowShip;
	iTruth			fDisplayOnMap;
	int32			fCustomID;
	iAllocatorID	fShipInfoClassID;
	iTruth			fHumanControlled;
	eShipOptions	fShipOptions;
	int32			fMetaDatabaseID;

protected:
	iMapPosition	fShipPosition;
};

#endif	// tShipInGame_h
