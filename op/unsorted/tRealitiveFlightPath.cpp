// Unit:      unsorted/tRealitiveFlightPath.cpp
// Functions: 0x00526a77 to 0x005277b0, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tEntityMgr.h"
#include "Tiger/tvectormath.h"

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

// HYPOTHESIS: a method of an unnamed class (a double time at +0x20 and a byte flag at +0x878, set
// when the time changes); with no class to name it is written as a __fastcall function.
// FUNCTION: STARFLEETOP 0x00526ac3
void __fastcall fn_00526ac3(void* p)
{
	char* object = (char*)p;
	double now = g_00c7c148;
	if (now != *(double*)(object + 0x20))
	{
		object[0x878] = 1;
		*(double*)(object + 0x20) = now;
	}
}

// HYPOTHESIS: a method of an unnamed class (ship IDs at +0x10 and +0x87c), written as a
// __fastcall function like the one above: true when either ship's docking object (slot 76 of its
// 0xad4 object) holds the other's ID at +0x144.
// FUNCTION: STARFLEETOP 0x00526adf
bool __fastcall fn_00526adf(void* p)
{
	char* object = (char*)p;
	tObject_0042496f* ship = (tObject_0042496f*)((tEntityMgr*)&gObject_008e1060)->fn_0042496f(*(int*)(object + 0x10));
	tObject_0042496f* other = (tObject_0042496f*)((tEntityMgr*)&gObject_008e1060)->fn_0042496f(*(int*)(object + 0x87c));
	if (ship && other)
	{
		char* docking = (char*)ship->field_0xad4->vfunction76();
		char* otherDocking = (char*)other->field_0xad4->vfunction76();
		if (docking && otherDocking)
		{
			if (*(int*)(docking + 0x144) == *(int*)(object + 0x87c) || *(int*)(otherDocking + 0x144) == *(int*)(object + 0x10))
			{
				return true;
			}
		}
	}
	return false;
}

// HYPOTHESIS: the type of the 24 elements of 0x58 bytes at +0x38 of tShipFlightPath, copied one by
// one through 0x00526d57, taken to be its assignment; no class name is known for it. Member types
// follow the widths of the copies, the double from its x87 load and store.
class fn_00526d57_Element
{
public:
	fn_00526d57_Element& operator=(const fn_00526d57_Element& other);
	long field_0;
	long field_4;
	long field_8;
	short field_c;
	long field_10;
	long field_14;
	short field_18;
	short field_1a;
	long field_1c;
	long field_20;
	long field_24;
	long field_28;
	short field_2c;
	double field_30;
	long field_38;
	long field_3c;
	long field_40;
	long field_44;
	long field_48;
	long field_4c;
	long field_50;
};

// HYPOTHESIS: the member types and names; the virtual's name and signature are unknown. The
// original stores the vtable after the copies, as a compiler-generated copy constructor does, so
// this constructor was probably not written out.
class tShipFlightPath
{
public:
	tShipFlightPath(const tShipFlightPath& other);
	virtual void vfunction1();
	long field_8;
	long field_c;
	long field_10;
	long field_14;
	long field_18;
	double field_20;
	long field_28;
	long field_2c;
	short field_30;
	long field_34;
	fn_00526d57_Element field_38[24];
};

// FUNCTION: STARFLEETOP 0x00526cdc
tShipFlightPath::tShipFlightPath(const tShipFlightPath& other)
{
	field_8 = other.field_8;
	field_c = other.field_c;
	field_10 = other.field_10;
	field_14 = other.field_14;
	field_18 = other.field_18;
	field_20 = other.field_20;
	field_28 = other.field_28;
	field_2c = other.field_2c;
	field_30 = other.field_30;
	field_34 = other.field_34;
	for (int i = 0; i < 24; i++)
		field_38[i] = other.field_38[i];
}

// FUNCTION: STARFLEETOP 0x00526d57
fn_00526d57_Element& fn_00526d57_Element::operator=(const fn_00526d57_Element& other)
{
	field_0 = other.field_0;
	field_4 = other.field_4;
	field_8 = other.field_8;
	field_c = other.field_c;
	field_10 = other.field_10;
	field_14 = other.field_14;
	field_18 = other.field_18;
	field_1a = other.field_1a;
	field_1c = other.field_1c;
	field_20 = other.field_20;
	field_24 = other.field_24;
	field_28 = other.field_28;
	field_2c = other.field_2c;
	field_30 = other.field_30;
	field_38 = other.field_38;
	field_3c = other.field_3c;
	field_40 = other.field_40;
	field_44 = other.field_44;
	field_48 = other.field_48;
	field_4c = other.field_4c;
	field_50 = other.field_50;
	return *this;
}

// HYPOTHESIS: four tables of 10001 shorts, one per quadrant, indexed by the first argument's
// magnitude in ten-thousandths; adding 1.5 * 2^23 leaves the rounded integer in the float's low bits.
extern short g_00898ca8[10001];
extern short g_0089daca[10001];
extern short g_008a28ec[10001];
extern short g_008a770e[10001];
// HYPOTHESIS: the scale and the rounding bias are float objects, not literals: the original loads
// the scale before the argument.
extern float g_007b0388;
extern float g_007b0390;

// FUNCTION: STARFLEETOP 0x00526ee6
short fn_00526ee6(float x, float y)
{
	if (x >= 0.0f && y >= 0.0f)
	{
		x = g_007b0390 * x + g_007b0388;
		return g_00898ca8[*(short*)&x];
	}
	if (x <= 0.0f && y >= 0.0f)
	{
		x = g_007b0388 - g_007b0390 * x;
		return g_0089daca[*(short*)&x];
	}
	if (x <= 0.0f && y < 0.0f)
	{
		x = g_007b0388 - g_007b0390 * x;
		return g_008a28ec[*(short*)&x];
	}
	if (x >= 0.0f && y <= 0.0f)
	{
		x = g_007b0390 * x + g_007b0388;
		return g_008a770e[*(short*)&x];
	}
	return 0;
}

void __stdcall fn_00527012(unsigned short* angle);

// HYPOTHESIS: turns the offset of a point from an origin by an angle, in place (x and y only), and
// adds the angle to a heading; the argument names and types. The original keeps this in ecx and
// reloads it for the call to 0x00527012, so both are probably members of one unnamed class.
// FUNCTION: STARFLEETOP 0x00526fa0
void __stdcall fn_00526fa0(tPoint3 origin, int angle, tPoint3* point, unsigned short* heading)
{
	if (point)
	{
		tPoint3 offset = *point - origin;
		point->x = Cosine(angle) * offset.x - Sine(angle) * offset.y;
		point->y = Sine(angle) * offset.x + Cosine(angle) * offset.y;
		if (heading)
		{
			*heading += angle;
			fn_00527012(heading);
		}
	}
}

// HYPOTHESIS: wraps a 13-bit value (an angle) into 0..0x1fff; the callee pops its argument and
// reads no this, so it is written as a __stdcall function.
// FUNCTION: STARFLEETOP 0x00527012
void __stdcall fn_00527012(unsigned short* angle)
{
	if ((short)*angle < 0)
	{
		*angle += 0x2000;
	}
	*angle &= 0x1fff;
}

// HYPOTHESIS: the argument types of fn_00524c17 and of this function; the callee pops its arguments
// here and reads no this, so it is written as a __stdcall function.
short fn_00524c17(int a, int b, int c);

// FUNCTION: STARFLEETOP 0x00527417
int __stdcall fn_00527417(int a, int b, int c)
{
	return abs(fn_00524c17(a, b, c));
}
