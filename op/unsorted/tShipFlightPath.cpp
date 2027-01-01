// Unit:      unsorted/tShipFlightPath.cpp
// Functions: 0x00527c91 to 0x00528585, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityMgr.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tShipFlightPath.h"
#include "unsorted/fn_005288cb_Object.h"

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
extern bool g_0096ea16;

// FUNCTION: STARFLEETOP 0x00527c91
void tShipFlightPath::vfunction2()
{
	if (g_00c7c148 == field_20)
	{
		return;
	}
	// MATCH-ONLY: the original reads the time again here instead of keeping the compared value.
	field_20 = *(volatile double*)&g_00c7c148;
	tObject_00423a6a_entity* entity = ((tEntityMgr*)&gObject_008e1060)->fn_004249d3(field_10);
	if (entity)
	{
		fn_00527ccd(entity);
		fn_00528032();
	}
}

#include <math.h>
#include <stdlib.h>
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/tHelmOfficerSystem.h"

short fn_00526ee6(float x, float y);
short fn_00524c17(int a, int b, int c);
// HYPOTHESIS: 0x00524c17 through the parameter types its callers pass: two headings, pushed without
// extension, and the address of the way to turn.
typedef short (*fn_00524c17_Headings)(short from, short to, int* way);

// HYPOTHESIS: an inline function of the original, by the copy its float parameter leaves on the x87
// stack; its name is not known.
inline int fn_inline_Angle(float radians)
{
	return (int)(radians * (4096.0 / kPi));
}

// Starts the path at the ship: its position, heading and speed (50 more or less for two values of
// field_14), and how it turns for the value of field_18: field_2c is the turn rate and field_30 the
// turn, in 0x2000 units to the circle. Cases 0 and 5 turn towards the ship's target point; when that
// lies outside the turning circle the turn ends on the tangent to it.
// HYPOTHESIS: not exact: the original loads field_18 for the switch into edx before it keeps the
// controller and the rate; here it is loaded into eax after both. Nothing else differs.
// FUNCTION: STARFLEETOP 0x00527ccd
void tShipFlightPath::fn_00527ccd(class tObject_00423a6a_entity* entity)
{
	tEntityShip* self = (tEntityShip*)entity;
	field_34 = 0;
	*(tPoint3*)field_28 = self->fCurrPos;
	((fn_00526d57_Element*)field_28)->field_18 = self->field_0x90;
	field_8 = self->vfunction63();
	if (field_14 == 3)
	{
		field_8 += 50.0f;
		if (field_8 > 310.0f)
		{
			field_8 = 310.0f;
		}
	}
	else if (field_14 == 2)
	{
		field_8 -= 50.0f;
		if (field_8 < 0.0f)
		{
			field_8 = 0.0f;
		}
	}
	((fn_00526d57_Element*)field_28)->field_14 = field_8;
	if (field_18 == 4)
	{
		field_2c = (long)self->vfunction65();
		field_30 = self->vfunction66(1);
	}
	else
	{
		tEntityShip* ship = (tEntityShip*)((tEntityMgr*)&gObject_008e1060)->fn_004249c0(self);
		if (ship)
		{
			tEntityControlShip* control = (tEntityControlShip*)ship->vfunction8();
			float rate = ship->field_8a4;
			switch (field_18)
			{
			case 3:
				field_2c = (long)-control->fn_0042222a(rate, 0);
				field_30 = -kAngle180;
				break;
			case 2:
				field_2c = 0;
				field_30 = 0;
				break;
			case 1:
				field_2c = (long)control->fn_0042222a(rate, 0);
				field_30 = kAngle180;
				break;
			case 0:
			case 5:
				{
					tPoint3 target = ship->fn_00415479();
					tPoint3 direction = target - *(tPoint3*)field_28;
					direction.mNormalize();
					short heading = ((fn_00526d57_Element*)field_28)->field_18;
					short targetHeading = fn_00526ee6(direction.x, direction.y);
					int way = 0;
					short turn = ((fn_00524c17_Headings)fn_00524c17)(heading, targetHeading, &way);
					if ((char)ship->field_ad4->vfunction79()->fn_0043bfc1())
					{
						field_2c = (long)ship->vfunction65();
						field_30 = turn;
					}
					else
					{
						if (turn < 0)
						{
							rate = -control->fn_0042222a(rate, 0);
						}
						else if (turn > 0)
						{
							rate = control->fn_0042222a(rate, 0);
						}
						else
						{
							field_30 = 0;
							break;
						}
						int wholeRate = (int)rate;
						float radius = 8192.0f / abs(wholeRate) * field_8 / (2 * kPi);
						short side;
						if (rate > 0.0f)
						{
							side = (heading + kAngle90) & kAngleMask;
						}
						else
						{
							side = heading - kAngle90;
							if (side < 0)
							{
								side += kAngle360;
							}
						}
						tPoint3 offset;
						offset.x = Cosine(side);
						offset.y = Sine(side);
						tPoint3 centre = *(tPoint3*)field_28 + offset * radius;
						tPoint3 toTarget = target - centre;
						float distance = toTarget.mLength();
						short bearing = fn_00526ee6(toTarget.x / distance, toTarget.y / distance);
						if (distance < radius)
						{
							field_2c = wholeRate;
							if (rate > 0.0f)
							{
								field_30 = kAngle270;
							}
							else
							{
								field_30 = -kAngle270;
							}
						}
						else
						{
							int tangentAngle = fn_inline_Angle(asin(radius / distance));
							if (rate < 0.0f)
							{
								bearing -= tangentAngle;
							}
							else
							{
								bearing += tangentAngle;
							}
							field_30 = ((fn_00524c17_Headings)fn_00524c17)(heading, bearing, 0);
							field_2c = wholeRate;
						}
					}
				}
				break;
			}
		}
	}
}

// HYPOTHESIS: the object is a tShipFlightPath (it is drawn with that class's 0x00528698) and the
// argument is the view; the class and signature here are the ones the callers use.
// FUNCTION: STARFLEETOP 0x00528532
void fn_00528532_Object::fn_00528532(long a)
{
	if (g_0096ea16)
	{
		tView3D* view = (tView3D*)a;
		view->mPrimitiveTexID(0);
		view->mSetShadeMode(5);
		view->mSetCullMode(0);
		view->mBlendEnable(0);
		tShipFlightPath* path = (tShipFlightPath*)this;
		if (path->vfunction1(view))
		{
			path->fn_00528698(view);
		}
	}
}
