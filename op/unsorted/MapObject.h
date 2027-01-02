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

// The members are the SDK's; the destructor of tMissionMap (0x0060e747) destroys the string. The
// constructor 0x0060e67a builds tMissionMap's fOffMapEdge, a tMapObjectType in the SDK, with 0x005298d0.
class tMapObjectType
{
public:
	tMapObjectType();	// 0x005298b0
	// HYPOTHESIS: the parameter types are those of the members they set.
	tMapObjectType( eMapObjectType objectType, long subType, eMapObjectType tacticalMapIcon, std::string specRecord );	// 0x005298d0
	bool fn_00529937( const tMapObjectType& other ) const;

	eMapObjectType		fObjectType;
	long				fSubType;
	eMapObjectType		fTacticalMapIcon;
	std::string			fSpecRecord;
};

#endif
