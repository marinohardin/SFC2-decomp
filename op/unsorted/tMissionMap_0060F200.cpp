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
void tMissionMap::fn_0060f200(int aIndex, tMapPoint aSquare)
{
	fInfo->field_210[aIndex]++;
	if (fInfo->field_210[aIndex] == 1)
		fInfo->field_f8[aIndex] = fn_0060f2d9(aSquare);
}

// FUNCTION: STARFLEETOP 0x0060f257
tPoint3 tMissionMap::fn_0060f257(long aIndex, bool *aFound)
{
	*aFound = fInfo->field_1e8[aIndex] != 0;
	return fInfo->field_08[aIndex];
}

// FUNCTION: STARFLEETOP 0x0060f295
tPoint3 tMissionMap::fn_0060f295(long aIndex, bool *aFound)
{
	*aFound = fInfo->field_210[aIndex] != 0;
	return fInfo->field_f8[aIndex];
}

// FUNCTION: STARFLEETOP 0x0060f2d9
tPoint3 tMissionMap::fn_0060f2d9(tMapPoint aSquare)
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
tMapPoint tMissionMap::fn_0060f35f(tPoint3 aLocation)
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

void __stdcall fn_0060eee6(int param_1);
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
void tMissionMap::fn_0060f3df(const fn_005298b0_Object& a1, int a2, int a3)
{
	tMapPoint square;
	square.x = (short)a2;
	square.y = (short)a3;
	a2 = a2 * 256 + a3;
	((fn_0052b011_Object &)fInfo->field_238[a2]).fn_0052b011((const fn_0052b011_Object &)a1);
	switch (a1.m_field0)
	{
	case kObjectNebula:
		{
			fn_0060ef9c_call call;
			call.plain = fn_0060ef9c;
			(this->*call.member)(a1.m_field4, square);
		}
		break;
	case kObjectBlackHole:
		fn_0060eb88(a1.m_field4, square);
		break;
	case kObjectFissure:
		fn_0060ec84(a1.m_field4, square);
		break;
	case kObjectOrganian:
		fn_0060ecfe(a1.m_field4, square);
		break;
	case kObjectPulsar:
		fn_0060ed78(a1.m_field4, square);
		break;
	case kObjectWormHole:
		fn_0060ec0a(a1.m_field4, square);
		break;
	case kObjectSun:
		fn_0060f17f(a1.m_field4, square);
		break;
	case kObjectPlanet:
		// HYPOTHESIS: an empty member the linker folded with others, under its claimed name.
		// MATCH-ONLY: the original pushes the square whole; that name takes a bool in its place.
		{
			int whole = *(int *)&square;
			((tBattles *)this)->tBattles::SQLFillUpdateStream((std::stringstream *)a1.m_field4, (bool &)whole);
		}
		break;
	case kObjectAsteroid:
		fn_0060eaca(a1.m_field4, square);
		break;
	case kObjectDustCloud:
		fn_0060ee6c(a1.m_field4, square);
		break;
	case kObjectCorpse:
		fn_0060edf2(a1.m_field4, square);
		break;
	case kObjectShipStart:
		fn_0060f200(a1.m_field4, square);
		break;
	case kObjectShipEnd:
		fn_0060ef4e(a1.m_field4, square);
		break;
	case kObjectAssigned:
		fn_0060efbb(a1.m_fieldC, square);
		break;
	case kObjectIonStorm:
		{
			fn_0060eee6_call call;
			call.plain = fn_0060eee6;
			(this->*call.member)(square);
		}
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0060f55f
tMapPoint tMissionMap::fn_0060f55f(const fn_005298b0_Object& aObject)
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
