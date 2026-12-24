//	MapObject.h: the kinds of object a mission map cell holds, as the SDK's MapObject.h declares
//	them.
#ifndef MapObject_h
#define MapObject_h

#include <string>

enum eMapObjectType
{
	kObjectEmptySpace,
	kObjectNebula,
	kObjectBlackHole,
	kObjectFissure,
	kObjectOrganian,
	kObjectPulsar,
	kObjectWormHole,
	kObjectSun,
	kObjectPlanet,
	kObjectAsteroid,
	kObjectDustCloud,
	kObjectCorpse,
	kObjectEnemyBase,
	kObjectPlayerBase,
	kObjectEnemyShip,
	kObjectAlliedShip,
	kObjectPlayerShip,
	kObjectShipStart,
	kObjectShipEnd,
	kObjectOffMapEdge,
	kObjectAssigned,
	kObjectIonStorm,
	kMaxObjects
};

// The members are the SDK's; the destructor of tMissionMap (0x0060e747) destroys the string.
class tMapObjectType
{
public:
	eMapObjectType		fObjectType;
	long				fSubType;
	eMapObjectType		fTacticalMapIcon;
	std::string			fSpecRecord;
};

#endif
