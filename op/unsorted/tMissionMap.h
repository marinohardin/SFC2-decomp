//	tMissionMap.h: the map a mission is played on, as the SDK's tmissionmap.h declares it.
#ifndef tMissionMap_h
#define tMissionMap_h

#include "Tiger/tbasic.h"

struct tPoint3;
class tMapObjectType;
class tMapInfo;

struct tMapPoint
{
	short	x;
	short	y;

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

protected:
	// +0x04: the SDK's const tMapObjectType fOffMapEdge, 0x1c bytes with its std::string. Held
	// as bytes until unsorted/MapObject.h declares the string.
	char fOffMapEdge[0x1c];
	tMapInfo *fInfo;		// +0x20
	iTruth fBlackHoleMap;	// +0x24
	// HYPOTHESIS: at 0x00c3ac8c; tAICaptain's 0x0051feca reads the map size there.
	static tMapPoint fMapSize;
};

// HYPOTHESIS: the mission map of the battle being played; tAICaptain's 0x0051feca converts
// points with it.
extern tMissionMap *g_0090b734;

#endif
