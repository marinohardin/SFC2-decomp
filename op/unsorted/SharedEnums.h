//	SharedEnums.h: the SDK's enumerations that several units of the game use (eClassTypes from the
//	SDK's ShipClasses.h, eTeamID and iNotifyEvents), declared once.
// Evidence:  the SDK's headers; their own file names here are not known (original file unknown)

#ifndef SharedEnums_h
#define SharedEnums_h 1

// The SDK's ship classes (ShipClasses.h).
enum eClassTypes
{
	kNoClassType = -1,
	kClassShuttle = 0,
	kClassPseudoFighter,
	kClassFreighter,
	kClassFrigate,
	kClassDestroyer,
	kClassWarDestroyer,
	kClassLightCruiser,
	kClassHeavyCruiser,
	kClassNewHeavyCruiser,
	kClassHeavyBattlecruiser,
	kClassCarrier,
	kClassDreadnought,
	kClassBattleship,
	kClassFirstShip = kClassShuttle,
	kClassLastShip = kClassBattleship,
	kClassListeningPost,
	kClassBaseStation,
	kClassBattleStation,
	kClassStarBase,
	kClassFirstBase = kClassListeningPost,
	kClassLastBase = kClassStarBase,
	kClassLastVessel = kClassLastBase,
	kClassMonster,
	kClassPlanets,
	kClassSpecial,
	kMaxClasses
};

// HYPOTHESIS: only the value the units use; the SDK's other teams are not listed.
enum eTeamID
{
	kNoTeam = -1
};

// HYPOTHESIS: only its size matters to the units; the SDK's values are not listed.
enum iNotifyEvents {};

#endif
