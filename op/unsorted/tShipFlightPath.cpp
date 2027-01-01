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

#include "unsorted/fn_00527958_Holder.h"

// HYPOTHESIS: a constant object, not a literal: the original negates it at run time.
const double g_007b03d8 = 0.00001;

// Lays out the legs of the path up to the time field_c: the turn first, in up to six chords of its
// circle (or in one leg when the ship stands still), then a straight leg for the time that is left.
// HYPOTHESIS: field_1c of a leg is the radius of the circle and field_20 to field_28 its centre, all
// floats, by the x87 stores here; the header has them as longs.
// FUNCTION: STARFLEETOP 0x00528032
void tShipFlightPath::fn_00528032()
{
	float time = 0.0f;
	short heading = ((fn_00526d57_Element*)field_28)->field_18;
	tPoint3 position = *(tPoint3*)field_28;
	float speed = field_8;
	if ((field_2c < -g_007b03d8 || field_2c > g_007b03d8) && (field_30 < -g_007b03d8 || field_30 > g_007b03d8))
	{
		short rate = (short)field_2c;
		float turnTime = fabs(field_30 / (float)rate);
		if (speed <= 0.0f)
		{
			fn_00526d57_Element leg;
			leg.fn_00527908();
			float legTime = turnTime < field_c ? turnTime : field_c;
			leg.field_10 = legTime;
			leg.field_14 = 0.0f;
			*(tPoint3*)&leg = position;
			leg.field_c = heading;
			leg.field_1a = rate;
			leg.field_18 = heading;
			time = legTime;
			heading = (short)(heading + rate * legTime);
			fn_005283f8(&leg);
		}
		else
		{
			float circumference = 8192.0f / abs(rate) * speed;
			float radius = circumference / (2 * kPi);
			float step = turnTime * (1.0f / 6.0f);
			short turn = fn_inline_Angle(step * speed / radius);
			short half = (kAngle180 - turn) / 2;
			short toChord = kAngle90 - half;
			short side;
			if (rate < 0)
			{
				toChord = -toChord;
				side = heading - kAngle90;
				if (side < 0)
				{
					side += kAngle360;
				}
			}
			else
			{
				side = (heading + kAngle90) & kAngleMask;
			}
			float chord = Sine(turn) * radius / Sine(half);
			for (int i = 0; time < field_c && i < 6; i++)
			{
				fn_00526d57_Element leg;
				leg.fn_00527908();
				float legTime = field_c - time;
				if (legTime > step)
				{
					legTime = step;
				}
				leg.field_10 = legTime;
				leg.field_18 = heading + toChord;
				if (leg.field_18 < 0.0f)
				{
					leg.field_18 += kAngle360;
				}
				leg.field_14 = chord / legTime;
				*(tPoint3*)&leg = position;
				leg.field_c = heading;
				leg.field_1a = rate;
				*(float*)&leg.field_1c = radius;
				((tPoint3*)&leg.field_20)->z = position.z;
				// The original takes the sine for both coordinates.
				((tPoint3*)&leg.field_20)->x = position.x + Sine(side) * radius;
				((tPoint3*)&leg.field_20)->y = position.y + Sine(side) * radius;
				time += legTime;
				position += *(tPoint3*)((fn_00527958_Holder*)&leg)->fn_00527958();
				heading = (short)(heading + rate * leg.field_10) & kAngleMask;
				fn_005283f8(&leg);
			}
		}
	}
	fn_00526d57_Element last;
	last.fn_00527908();
	if ((field_2c > -g_007b03d8 && field_2c < g_007b03d8) || time < field_c)
	{
		last.field_10 = field_c - time;
		last.field_14 = speed;
		last.field_18 = heading;
		last.field_1a = 0;
		*(tPoint3*)&last = position;
		last.field_c = heading;
		*(float*)&last.field_1c = 0.0f;
		*(tPoint3*)&last.field_20 = position;
		position += *(tPoint3*)((fn_00527958_Holder*)&last)->fn_00527958();
		fn_005283f8(&last);
	}
}

// HYPOTHESIS: constant objects, not literals, as g_007b03d8: the original copies the second one from
// memory where a literal would be stored directly.
const float g_007b03e0 = 0.25f;
const float g_007b03e4 = 0.2f;

// Adds a leg to the path. A leg that is fast enough and long enough is cut into short ones, each
// starting where the one before it ends; a full path drops the rest.
// FUNCTION: STARFLEETOP 0x005283f8
void tShipFlightPath::fn_005283f8(fn_00526d57_Element* leg)
{
	if (leg->field_14 > 25.0f && leg->field_10 - g_007b03e0 > g_007b03d8)
	{
		float timeLeft = leg->field_10;
		short heading = leg->field_c;
		float step = g_007b03e4;
		tPoint3 position = *(tPoint3*)leg;
		fn_00526d57_Element part;
		part = *leg;
		do
		{
			timeLeft -= step;
			*(tPoint3*)&part = position;
			part.field_c = heading;
			part.field_10 = step;
			field_38[field_34++] = part;
			if (timeLeft > g_007b03d8)
			{
				if (timeLeft - g_007b03e4 > g_007b03d8)
				{
					step = g_007b03e4;
				}
				else
				{
					step = timeLeft;
				}
				position += *(tPoint3*)((fn_00527958_Holder*)&part)->fn_00527958();
				heading = (short)(heading + part.field_1a * part.field_10) & kAngleMask;
			}
		} while (timeLeft > g_007b03d8 && field_34 < 24);
	}
	else
	{
		field_38[field_34++] = *leg;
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

// HYPOTHESIS: the entity whose paths are drawn, -1 for all, by the comparison with field_10 here.
extern long g_0085922c;
// A short, as 0x00523222 clears it; here each bit switches on one kind of path.
extern short g_0096ea1a;

// Says whether this path is to be drawn, and if so sets the colour for its field_18 and an identity
// model matrix. The bits of g_0096ea1a choose the values of field_18 and field_14 that are shown.
// FUNCTION: STARFLEETOP 0x00528585
bool tShipFlightPath::vfunction1(class tView3D* view)
{
	if (field_34 > 0 && (g_0085922c == -1 || g_0085922c == field_10))
	{
		bool show18 = false;
		switch (field_18)
		{
		case 0:
			if (g_0096ea1a & 0x08)
			{
				show18 = true;
			}
			break;
		case 1:
			if (g_0096ea1a & 0x01)
			{
				show18 = true;
			}
			break;
		case 2:
			if (g_0096ea1a & 0x02)
			{
				show18 = true;
			}
			break;
		case 3:
			if (g_0096ea1a & 0x04)
			{
				show18 = true;
			}
			break;
		case 4:
			if (g_0096ea1a & 0x20)
			{
				show18 = true;
			}
			break;
		case 5:
			if (g_0096ea1a & 0x10)
			{
				show18 = true;
			}
			break;
		}
		bool show14 = false;
		switch (field_14)
		{
		case 0:
			if (g_0096ea1a & 0x80)
			{
				show14 = true;
			}
			break;
		case 2:
			if (g_0096ea1a & 0x40)
			{
				show14 = true;
			}
			break;
		case 3:
			if (g_0096ea1a & 0x100)
			{
				show14 = true;
			}
			break;
		}
		if (show18 && show14)
		{
			// Left unset for any other value of field_18, as in the original.
			float red;
			float green;
			float blue;
			switch (field_18)
			{
			case 0:
				red = 1.0f;
				green = 1.0f;
				blue = 1.0f;
				break;
			case 1:
				red = 0.0f;
				green = 0.0f;
				blue = 1.0f;
				break;
			case 2:
				red = 0.0f;
				green = 1.0f;
				blue = 0.0f;
				break;
			case 3:
				red = 1.0f;
				green = 0.0f;
				blue = 0.0f;
				break;
			case 4:
				red = 1.0f;
				green = 1.0f;
				blue = 0.0f;
				break;
			case 5:
				red = 0.0f;
				green = 1.0f;
				blue = 1.0f;
				break;
			}
			view->mVtxColor(red, green, blue);
			view->mSetModelMtx(tMatrix());
			return true;
		}
	}
	return false;
}
