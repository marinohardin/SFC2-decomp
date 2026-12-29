//	tMissionMap.h: the map a mission is played on, as the SDK's tmissionmap.h declares it.
#ifndef tMissionMap_h
#define tMissionMap_h

#include "Tiger/tbasic.h"
#include "unsorted/MapObject.h"
#include "unsorted/fn_005298A6.h"

struct tPoint3;
class tMapObjectType;
class tMapInfo;

struct tMapPoint
{
	short	x;
	short	y;

// MATCH-ONLY: only fn_0060E584.cpp defines the switch: the constructor of tMapInfo sets the point
// before it builds its array of map objects. The other units keep the class without a constructor.
#ifdef tMapPoint_constructor
	tMapPoint(short aX, short aY) : x(aX), y(aY) {}
#endif

	void operator=(tMapPoint rhs)
	{
		x = rhs.x;
		y = rhs.y;
	}
};

class tMissionMap
{
public:
	tMissionMap(void);
	virtual ~tMissionMap();

	// Map to screen location conversion
	tPoint3 mConvertLocation(tMapPoint);
	// screen to map location conversion
	tMapPoint m3DToMapPoint(tPoint3 LocationIn3D);

	const tMapObjectType& mGetMapData(tPoint3 locationIn3D);	// 0x0060e9bc
	const tMapObjectType& mGetMapData(long x, long y);

	// tAICloakOfficer::vfunction3 (0x00514ba4) tests the byte at +0x24.
	iTruth mIsThisABlackHoleMap(void) { return fBlackHoleMap; }
	// returns map width and height
	static tMapPoint mGetMapDimension(void) { return fMapSize; }

	// HYPOTHESIS: members of this class: they stand between its functions and pass ecx through
	// untouched to 0x0060f2d9, which turns the map square into a point (perhaps the SDK's
	// mConvertLocation). The first argument is never read; its type is unknown.
	tPoint3 dc_ConvertSquareToLocation(tMapPoint aSquare);
	// HYPOTHESIS: 0x0045c2be calls these three on the map: a square from two numbers, and two
	// points by an index below 0x14, each with a flag that says whether there is one.
	tMapPoint fn_0060e904(long a1, long a2);
	// Whether the square is empty and has nothing near it: 0x0060e904 looks for such a square.
	bool fn_0060e817(long a1, long a2);
	tPoint3 dc_GetShipEnd(long aIndex, bool *aFound);
	tPoint3 dc_GetShipStart(long aIndex, bool *aFound);
	// HYPOTHESIS: the square a point lies in (perhaps the SDK's m3DToMapPoint).
	tMapPoint dc_ConvertLocationToSquare(tPoint3 aLocation);
	// HYPOTHESIS: each notes the place of one of 0x14 numbered objects; 0x0060ef4e counts from 0x20.
	void dc_AddShipEnd(int a1, tMapPoint aSquare);
	void dc_AddShipStart(int aIndex, tMapPoint aSquare);
	// The first square holding an object equal to the given one, else (-1, -1).
	tMapPoint dc_FindObject(const fn_005298b0_Object& aObject);
	// 0x0060eaca does read its first argument: the kind of the first entity it sends.
	void dc_SendCreateAsteroidAndDustCloud(int kind, tMapPoint aSquare);
	void dc_SendCreateBlackHole(int param_1, tMapPoint aSquare);
	void dc_SendCreateWormHole(int param_1, tMapPoint aSquare);
	void dc_SendCreateFissure(int param_1, tMapPoint aSquare);
	void dc_SendCreateOrganian(int param_1, tMapPoint aSquare);
	void dc_SendCreatePulsar(int param_1, tMapPoint aSquare);
	void dc_SendCreateCorpse(int param_1, tMapPoint aSquare);
	void dc_SendCreateDustCloud(int param_1, tMapPoint aSquare);
#ifdef tMissionMap_fn_0060efbb	// MATCH-ONLY: only the unit that defines it needs <string>
	// Sends the message that creates a ship of the named class on the square.
	void dc_SendCreateShip(std::string aName, tMapPoint aSquare);
#endif
	void dc_SendCreateSun(int param_1, tMapPoint aSquare);
	// HYPOTHESIS: 0x0060d234 calls these two on the map: the first with the map's height and width,
	// the second with each object of the script's map and its place. The return types are unknown.
	void fn_0060e7a5(long a1, long a2);
	void dc_PlaceObject(const fn_005298b0_Object& object, int a2, int a3);

protected:
	// +0x04: the SDK's const tMapObjectType fOffMapEdge (const left off), 0x1c bytes.
	// HYPOTHESIS: fn_005298b0_Object is tMapObjectType under a placeholder name: the constructor
	// 0x0060e67a builds this member with 0x005298d0, which is claimed on that class.
	fn_005298b0_Object fOffMapEdge;
	tMapInfo *fInfo;		// +0x20
	iTruth fBlackHoleMap;	// +0x24
	// HYPOTHESIS: at 0x00c3ac8c; tAICaptain's 0x0051feca reads the map size there.
	static tMapPoint fMapSize;
};

// HYPOTHESIS: the mission map of the battle being played; tAICaptain's 0x0051feca converts
// points with it.
extern tMissionMap *g_0090b734;

#endif
