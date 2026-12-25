// Unit:      unsorted/fn_0069A000.cpp
// Functions: 0x0069a01a to 0x0069afc0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "unsorted/tApplication.h"
#include "unsorted/tDMPEvt.h"

// HYPOTHESIS: the value this accessor answers lives in a global, not in the application object.
extern int g_00c69d08;

// HYPOTHESIS: the object fn_0040c28c answers is polymorphic and its second virtual returns a byte;
// its class is not known.
class fn_0069a170_Object
{
public:
	virtual void vfunction1();
	virtual unsigned char vfunction2();
};

class fn_0040c28c_object;
fn_0040c28c_object *fn_0040c28c();

// FUNCTION: STARFLEETOP 0x0069a170
int fn_0069a170()
{
	fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
	if (object && object->vfunction2() == 1)
		return 1;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069aa00
int tApplication::fn_0069aa00()
{
	return g_00c69d08;
}

// HYPOTHESIS: the thrown value is a plain int.
// FUNCTION: STARFLEETOP 0x0069aa10
void fn_0069aa10(int param_1)
{
	throw param_1;
}

// The last argument is not used.
// FUNCTION: STARFLEETOP 0x0069ab80
unsigned char tDMPEvt::mGetLocalMousePos(int *x, int *y, void *a, void *b)
{
	POINT point;

	if (x)
		*x = 0;
	if (y)
		*y = 0;
	if (!a)
		return 0;
	if (!GetCursorPos(&point))
		return 0;
	if (!ScreenToClient((HWND)a, &point))
		return 0;
	if (x)
		*x = point.x;
	if (y)
		*y = point.y;
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069ac10
bool fn_0069ac10()
{
	return GetKeyState(VK_CONTROL) < 0;
}

// FUNCTION: STARFLEETOP 0x0069ac30
bool fn_0069ac30()
{
	return GetKeyState(VK_SHIFT) < 0;
}

// The tangent of every angle, 0x2000 to the full circle.
extern float gTangentTable[];

// The angle of the direction (x, y), 0x2000 to the full circle: a binary search of the quadrant's
// part of the tangent table.
// FUNCTION: STARFLEETOP 0x0069afc0
short ArcTangent(float x, float y)
{
	short start;
	short stop;

	if (x > 0.0f) {
		if (y > 0.0f) {
			start = 1;
			stop = 0x800;
		}
		else if (y < 0.0f) {
			start = 0x1800;
			stop = 0x2000;
		}
		else
			return 0;
	}
	else if (x < 0.0f) {
		if (y > 0.0f) {
			start = 0x800;
			stop = 0x1000;
		}
		else if (y < 0.0f) {
			start = 0x1000;
			stop = 0x1800;
		}
		else
			return 0x1000;
	}
	else {
		if (y > 0.0f)
			return 0x800;
		if (y < 0.0f)
			return 0x1800;
	}

	float tangent = y / x;
	short middle = (start + stop) >> 1;
	do {
		if (gTangentTable[middle] > tangent)
			stop = middle;
		else
			start = middle;
		middle = (start + stop) >> 1;
	} while (middle != start);

	return middle;
}
