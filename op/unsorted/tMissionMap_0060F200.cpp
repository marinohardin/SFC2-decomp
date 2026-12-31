// Unit:      unsorted/tMissionMap_0060F200.cpp
// Functions: 0x0060f200 to 0x0060f55f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: 0x0060f3df calls 0x0060efbb, which takes a string.
#define tMissionMap_fn_0060efbb
#include <string>

#include "unsorted/fn_0052afe4_Object.h"
#include "unsorted/tBattles.h"
#include "unsorted/tMapInfo.h"
#include "unsorted/tMissionMap.h"

// FUNCTION: STARFLEETOP 0x0060f200
void tMissionMap::dc_AddShipStart(int aIndex, tMapPoint aSquare)	// for kObjectShipStart
{
	fInfo->field_210[aIndex]++;
	if (fInfo->field_210[aIndex] == 1)
		fInfo->field_f8[aIndex] = dc_ConvertSquareToLocation(aSquare);
}

// FUNCTION: STARFLEETOP 0x0060f257
tPoint3 tMissionMap::dc_GetShipEnd(long aIndex, bool *aFound)	// the location stored for kObjectShipEnd
{
	*aFound = fInfo->field_1e8[aIndex] != 0;
	return fInfo->field_08[aIndex];
}

// FUNCTION: STARFLEETOP 0x0060f295
tPoint3 tMissionMap::dc_GetShipStart(long aIndex, bool *aFound)	// the location stored for kObjectShipStart
{
	*aFound = fInfo->field_210[aIndex] != 0;
	return fInfo->field_f8[aIndex];
}

// FUNCTION: STARFLEETOP 0x0060f2d9
tPoint3 tMissionMap::dc_ConvertSquareToLocation(tMapPoint aSquare)
{
	tPoint3 location;
	if (fInfo->field_00.y == 256 && fInfo->field_00.x == 256)
	{
		location.y = (128 - aSquare.x) * 16;
		location.x = (aSquare.y - 128) * 16;
	}
	else
	{
		location.y = (fInfo->field_00.y / 2 - aSquare.x) * 100;
		location.x = (aSquare.y - fInfo->field_00.x / 2) * 100;
	}
	location = tPoint3(-location.x, location.y, 0.0f);
	return location;
}

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;	// 0x007b6498

// FUNCTION: STARFLEETOP 0x0060f35f
tMapPoint tMissionMap::dc_ConvertLocationToSquare(tPoint3 aLocation)
{
	float x;
	float y;
	if (fInfo->field_00.y == 256 && fInfo->field_00.x == 256)
	{
		x = aLocation.x * 0.0625 + kFloatToInt;
		y = aLocation.y * 0.0625 + kFloatToInt;
	}
	else
	{
		x = aLocation.x * 0.01 + kFloatToInt;
		y = aLocation.y * 0.01 + kFloatToInt;
	}
	x = -x;
	tMapPoint square;
	square.x = (short)(fInfo->field_00.y / 2 - *(int *)&y);
	square.y = (short)(fInfo->field_00.x / 2 - *(int *)&x);
	return square;
}

void __stdcall dc_SendCreateIonStorm(int param_1);
void __stdcall fn_0060ef9c(int, tMapPoint);

// MATCH-ONLY: the original loads ecx with the map before 0x0060eee6 and 0x0060ef9c, as for members;
// their claimed symbols are free __stdcall functions, so they are called through a member pointer.
union fn_0060eee6_call
{
	void (__stdcall *plain)(int);
	void (tMissionMap::*member)(tMapPoint);
};
union fn_0060ef9c_call
{
	void (__stdcall *plain)(int, tMapPoint);
	void (tMissionMap::*member)(int, tMapPoint);
};

// Puts an object on a square of the map and creates what it stands for.
// FUNCTION: STARFLEETOP 0x0060f3df
void tMissionMap::dc_PlaceObject(const fn_005298b0_Object& object, int a2, int a3)
{
	tMapPoint square;
	square.x = (short)a2;
	square.y = (short)a3;
	a2 = a2 * 256 + a3;
	((fn_0052b011_Object &)fInfo->field_238[a2]).fn_0052b011((const fn_0052b011_Object &)object);
	switch (object.m_field0)
	{
	case kObjectNebula:
		{
			fn_0060ef9c_call call;
			call.plain = fn_0060ef9c;
			(this->*call.member)(object.m_field4, square);
		}
		break;
	case kObjectBlackHole:
		dc_SendCreateBlackHole(object.m_field4, square);
		break;
	case kObjectFissure:
		dc_SendCreateFissure(object.m_field4, square);
		break;
	case kObjectOrganian:
		dc_SendCreateOrganian(object.m_field4, square);
		break;
	case kObjectPulsar:
		dc_SendCreatePulsar(object.m_field4, square);
		break;
	case kObjectWormHole:
		dc_SendCreateWormHole(object.m_field4, square);
		break;
	case kObjectSun:
		dc_SendCreateSun(object.m_field4, square);
		break;
	case kObjectPlanet:
		// HYPOTHESIS: an empty member the linker folded with others, under its claimed name.
		// MATCH-ONLY: the original pushes the square whole; that name takes a bool in its place.
		{
			int whole = *(int *)&square;
			((tBattles *)this)->tBattles::SQLFillUpdateStream((std::stringstream *)object.m_field4, (bool &)whole);
		}
		break;
	case kObjectAsteroid:
		dc_SendCreateAsteroidAndDustCloud(object.m_field4, square);
		break;
	case kObjectDustCloud:
		dc_SendCreateDustCloud(object.m_field4, square);
		break;
	case kObjectCorpse:
		dc_SendCreateCorpse(object.m_field4, square);
		break;
	case kObjectShipStart:
		dc_AddShipStart(object.m_field4, square);
		break;
	case kObjectShipEnd:
		dc_AddShipEnd(object.m_field4, square);
		break;
	case kObjectAssigned:
		dc_SendCreateShip(object.m_fieldC, square);
		break;
	case kObjectIonStorm:
		{
			fn_0060eee6_call call;
			call.plain = dc_SendCreateIonStorm;
			(this->*call.member)(square);
		}
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0060f55f
tMapPoint tMissionMap::dc_FindObject(const fn_005298b0_Object& aObject)
{
	tMapPoint square;
	for (square.y = 0; square.y < fInfo->field_00.x; square.y++)
	{
		for (square.x = 0; square.x < fInfo->field_00.y; square.x++)
		{
			if (((const fn_005298b0_Object &)fInfo->field_238[square.x * 256 + square.y]).fn_00529937(aObject))
				return square;
		}
	}
	square.x = -1;
	square.y = -1;
	return square;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060f5f2
void fn_0060f5f2()
{
	atexit( fn_004bd431 );
}
