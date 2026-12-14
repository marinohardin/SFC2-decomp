// Unit:      unsorted/tShipInGame.cpp
// The struct the scripts and the game pass ships in; declarations follow the SDK's headers.

#include "Tiger/tbasic.h"
#include "Common/DynamicAllocator.h"

#include "unsorted/SharedEnums.h"
// eClassTypes and eTeamID are declared in unsorted/SharedEnums.h; these comment lines keep
// the line numbers.
//
//
//
//
//
//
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

// FUNCTION: STARFLEETOP 0x0053430f
tShipInGame::tShipInGame() :
	fClassName( NULL ),
	fCustomName( NULL ),
	fClassType( kNoClassType ),
	fShipBPV( 0 ),
	fStartX( -1 ),
	fStartY( -1 ),
	fEndX( -1 ),
	fEndY( -1 ),
	fTeam( kNoTeam ),
	fScriptCallbackID( -1 ),
	fCreateShadowShip( kFalse ),
	fDisplayOnMap( kFalse ),
	fCustomID( -1 ),
	fShipInfoClassID( kNoAllocatorID ),
	fShipPosition( kStartPosition_Specified )
{
}
