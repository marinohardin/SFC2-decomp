//	tObject_0096eca8.h: the global object at 0x0096eca8, used by the AI officers.

#ifndef tObject_0096eca8_h
#define tObject_0096eca8_h

#include "tEntity.h"

class tObject_00528a11;
class tRealitiveFlightPath;

// HYPOTHESIS: what 0x00527afe returns; only the angle at +0x18 is known, from 0x005169e0.
class tObject_00527afe
{
public:
	char field_0x0[0x18];
	short field_0x18;
};

// HYPOTHESIS: what 0x00528ddb returns for an entity ID; tAIHelmOfficer's 0x00515ea9 passes
// its target ID with 0, 4 and 0, and reads only a point from the result.
class tObject_00528ddb
{
public:
	// HYPOTHESIS: returns a point by value; 0x00515ea9 copies it to 0x80 of the officer.
	tPoint3 fn_00527c51();
	// HYPOTHESIS: returns a point by value for a fraction; 0x00515f27 passes 0.2 or 0.99.
	tPoint3 fn_00527bfd(float param_1);
	// HYPOTHESIS: a signed value; 0x005169e0 keeps only its sign as a turn direction.
	int fn_0055e617();
	// HYPOTHESIS: returns an object whose short at +0x18 0x005169e0 reads as an angle.
	tObject_00527afe *fn_00527afe();
	// HYPOTHESIS: an angle 0x005169e0 adds to the one above.
	short fn_00527b02();
};

// HYPOTHESIS: the global at 0x0096eca8; 0x005143d2 takes a float from it.
class tObject_0096eca8
{
public:
#ifdef tObject_0096eca8_CONSTRUCTED
	// MATCH-ONLY: the switch is set by the unit that defines the global alone.
	// HYPOTHESIS: 0x0052887d passes 1.0 to 0x00538c23, which stores its argument at +0.
	tObject_0096eca8(float param_1);
	// HYPOTHESIS: 0x0052888e registers 0x0052889a to run at exit.
	~tObject_0096eca8();
#endif
	// HYPOTHESIS: a time; 0x00529416 and 0x0052944d reject arguments at or past it.
	float field_0x0;
	// HYPOTHESIS: the flight path for a selector and an index (-1 by default); not yet matched.
	tRealitiveFlightPath *fn_00528b17(int *param_1, int param_2);
	// HYPOTHESIS: the argument types follow the pushes; the result is the path's angle.
	short fn_00529416(float param_1, int param_2, int *param_3);
	float fn_00528a88();
	// HYPOTHESIS: 0x005146f0 passes 0 and its selector; the float returned is not used there.
	float fn_0052944d(float param_1, int *param_2);
	// HYPOTHESIS: as 0x0052944d with a second float; 0x005113c3 passes 0, 80 and its selector
	// and compares the result with 1000.
	float fn_0052954f(float param_1, float param_2, int *param_3);
	// HYPOTHESIS: the argument types; 0x00515ea9 passes an entity ID, then 0, 4 and 0.
	tObject_00528ddb *fn_00528ddb(int aID, int param_2, int param_3, char param_4);
	// HYPOTHESIS: takes an entity ID; 0x0051692e passes the helm officer's ship ID.
	void fn_00528dad(int aID);
	// HYPOTHESIS: a distance between two entities; 0x0052008f passes the captain's ship ID
	// and the ID its current order names.
	float fn_00528fbc(int aID, int aOtherID);
	// HYPOTHESIS: the direction from one entity to another; 0x00517f6e subtracts it from 0x2000.
	unsigned int fn_00528ed7(int aID, int aOtherID);
	// HYPOTHESIS: takes a float by reference and a selector; tAICaptain's 0x005200c8 passes 0.025
	// and then reads a point at that float. The float returned is not used there.
	float fn_00529485(float &aValue, const tObject_00528a11 &aSelector);
	// HYPOTHESIS: fills in a time and a distance for a selector; 0x00415b96 compares the second with
	// the distance between two ships and divides by the first.
	void fn_005294aa(float &aTime, float &aDistance, const tObject_00528a11 &aSelector);
	// HYPOTHESIS: 0x005249e6 passes a time, an entity ID and its selector, and asks 0x00529512
	// for the opposite direction only when this is true.
	bool fn_005294dc(float aTime, int aID, const tObject_00528a11 &aSelector);
	// HYPOTHESIS: how long after the time the direction is the angle; 1000 for never.
	float fn_00529512(float aTime, const short &aAngle, int aID, const tObject_00528a11 &aSelector);
	// HYPOTHESIS: whether a target lies in a weapon's reach. The drone officer's slot 18
	// (0x00511aaa) calls it on the global and tests the byte it returns, passing an entry's
	// range as a float, its ship ID, its target ID, a float and a float to fill in; the plasma
	// officer's 0x005138bf passes 400.0 as the first argument.
	bool fn_00528fd1(float param_1, int aID, int aTargetID, float param_4, float *param_5);
};

extern tObject_0096eca8 gObject_0096eca8;

#endif	// tObject_0096eca8_h
