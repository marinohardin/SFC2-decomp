// Unit:      unsorted/tShipInGame.cpp
// The struct the scripts and the game pass ships in; declarations follow the SDK's headers.

#include "unsorted/tShipInGame.h"
// The struct and its enums are declared in unsorted/tShipInGame.h; the empty lines keep the line
// numbers.



















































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
