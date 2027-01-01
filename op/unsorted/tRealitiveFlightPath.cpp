// Unit:      unsorted/tRealitiveFlightPath.cpp
// Functions: 0x00526a77 to 0x005277b0, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tEntityMgr.h"
#include "Tiger/tvectormath.h"

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

#include "unsorted/tRealitiveFlightPath.h"

void __fastcall fn_00526ac3(void* p);

// FUNCTION: STARFLEETOP 0x00526a77
void tRealitiveFlightPath::vfunction2()
{
	fn_00526ac3(this);
	if (m878)
	{
		m878 = false;
		fn_00526b55();
		if (field_34 >= 1)
		{
			ma1c = m898[0].m0 - ma18;
			if (ma1c < 0.0f)
			{
				ma1c = 0.0f;
			}
		}
	}
}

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

#include "unsorted/tObject_0096eca8.h"

// FUNCTION: STARFLEETOP 0x00526b55
void tRealitiveFlightPath::fn_00526b55()
{
	bool docked = false;
	tShipFlightPath* own = (tShipFlightPath*)gObject_0096eca8.fn_00528ddb(field_10, field_14, field_18, 0);
	if (m87c != -1)
	{
		tShipFlightPath* other = (tShipFlightPath*)gObject_0096eca8.fn_00528ddb(m87c, m880, m884, 0);
		if (fn_00526adf(this))
		{
			docked = true;
		}
		if (!docked && other->field_34 == 1 && ((fn_00526d57_Element*)other->field_28)->field_14 <= 0.00001)
		{
			m889 = *(tPoint3*)other->field_28;
			m896 = ((fn_00526d57_Element*)other->field_28)->field_c;
		}
		else
		{
			m888 = true;
			if (!docked)
			{
				field_34 = fn_0052702f(other, own);
			}
			else
			{
				tShipFlightPath ownCopy(*own);
				tShipFlightPath otherCopy(*other);
				int i;
				for (i = 0; i < ownCopy.field_34; i++)
				{
					ownCopy.field_38[i].field_14 = 0.0f;
				}
				for (i = 0; i < otherCopy.field_34; i++)
				{
					otherCopy.field_38[i].field_14 = 0.0f;
				}
				field_34 = fn_0052702f(&otherCopy, &ownCopy);
			}
			goto done;	// MATCH-ONLY: 0x00526b55; a call and a return here put the two branches above in another order
		}
	}
	m888 = false;
	*(fn_00526d57_Element*)field_28 = *(fn_00526d57_Element*)own->field_28;
	field_2c = own->field_2c;
	field_30 = own->field_30;
	field_34 = own->field_34;
	int i;
	for (i = 0; i < field_34; i++)
	{
		field_38[i] = own->field_38[i];
	}
done:
	fn_00526de4();
}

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

short fn_00526ee6(float x, float y);

// FUNCTION: STARFLEETOP 0x00526de4
void tRealitiveFlightPath::fn_00526de4()
{
	for (unsigned char i = 0; i < field_34; i++)
	{
		tPoint3 offset = m889 - *(tPoint3*)&field_38[i];
		float distance = offset.mLength();
		m898[i].m0 = distance;
		if (distance != 0.0f)
		{
			m898[i].me = fn_00526ee6(offset.x / distance, offset.y / distance);
			m898[i].mc = fn_00526ee6(-(offset.x / distance), -(offset.y / distance));
		}
		else
		{
			m898[i].me = 0;
			m898[i].mc = 0;
		}
		int mode = 0;
		m898[i].m4 = fn_00527417(field_38[i].field_18, m898[i].me, &mode);
		m898[i].m8 = mode;
	}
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
// adds the angle to a heading; the argument names. A member because 0x0052702f calls it with its
// this, which the original reloads for the call to 0x00527012, so that is probably a member too.
// FUNCTION: STARFLEETOP 0x00526fa0
void tRealitiveFlightPath::fn_00526fa0(tPoint3 origin, short angle, tPoint3* point, unsigned short* heading)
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

#include "unsorted/fn_00527958_Holder.h"

// HYPOTHESIS: a float object holding 1000, declared as in unsorted/fn_00526000.cpp.
extern float g_007b038c;
// HYPOTHESIS: a double object holding 0.00001, not a literal: the original adds the step to it.
extern double g_007b0398;

// FUNCTION: STARFLEETOP 0x0052702f
unsigned char tRealitiveFlightPath::fn_0052702f(const tShipFlightPath* a, const tShipFlightPath* b)
{
	if (a->field_34 && b->field_34)
	{
		unsigned char bIndex = 0;
		unsigned char aIndex = 0;
		field_34 = 0;
		double total = 0.0;
		double bTime = b->field_38[0].field_10;
		double aTime = a->field_38[0].field_10;
		short aHeading = ((fn_00526d57_Element*)a->field_28)->field_c;
		tPoint3 aPoint = *(tPoint3*)a->field_28;
		tPoint3 aMove(0.0f, 0.0f, 0.0f);
		tPoint3 bMove(0.0f, 0.0f, 0.0f);
		short bHeading = ((fn_00526d57_Element*)b->field_28)->field_c;
		tPoint3 bPoint = *(tPoint3*)b->field_28;
		tPoint3 point = bPoint;
		unsigned short heading = bHeading;
		fn_00526fa0(aPoint, -aHeading, &point, &heading);
		while (total < field_c)
		{
			if (bIndex >= b->field_34 && aIndex >= a->field_34)
			{
				break;
			}
			if (field_34 >= 24)
			{
				break;
			}
			if (g_007b038c == bTime && g_007b038c == aTime)
			{
				break;
			}
			double step = bTime < aTime ? bTime : aTime;
			float duration = step;
			field_38[field_34].field_10 = step;
			fn_00526d57_Element* aLeg = (fn_00526d57_Element*)&a->field_38[aIndex];
			fn_00526d57_Element* bLeg = (fn_00526d57_Element*)&b->field_38[bIndex];
			*(tPoint3*)&field_38[field_34] = point;
			field_38[field_34].field_c = heading;
			field_38[field_34].field_1a = bLeg->field_1a;
			aMove = *(tPoint3*)((fn_00527958_Holder*)aLeg)->fn_00527965() * (aLeg->field_14 * duration);
			bMove = *(tPoint3*)((fn_00527958_Holder*)bLeg)->fn_00527965() * (bLeg->field_14 * duration);
			short aTurn = aLeg->field_1a * duration;
			short bTurn = bLeg->field_1a * duration;
			bPoint += bMove;
			aPoint += aMove;
			bHeading += bTurn;
			aHeading += aTurn;
			point = bPoint;
			heading = bHeading;
			fn_00526fa0(aPoint, -aHeading, &point, &heading);
			tPoint3 offset = point - *(tPoint3*)&field_38[field_34];
			float length = offset.mLength();
			if (length != 0.0f)
			{
				field_38[field_34].field_18 = fn_00526ee6(offset.x / length, offset.y / length);
				field_38[field_34].field_14 = length / step;
			}
			else
			{
				field_38[field_34].field_18 = 0;
				field_38[field_34].field_14 = 0.0f;
			}
			total += step;
			field_34++;
			if (step - g_007b0398 < bTime && g_007b0398 + step > bTime)
			{
				if (bIndex + 1 < b->field_34)
				{
					bIndex++;
					bTime = b->field_38[bIndex].field_10;
				}
				else
				{
					bTime = g_007b038c;
				}
			}
			else
			{
				bTime -= step;
			}
			if (step - g_007b0398 < aTime && aTime < g_007b0398 + step)
			{
				if (aIndex + 1 < a->field_34)
				{
					aIndex++;
					aTime = a->field_38[aIndex].field_10;
				}
				else
				{
					aTime = g_007b038c;
				}
			}
			else
			{
				aTime -= step;
			}
		}
		m889.mSet(0.0f, 0.0f, 0.0f);
		m896 = 0;
		return field_34;
	}
	return 0;
}

// HYPOTHESIS: the argument types of fn_00524c17 and of this function follow the words 0x0052628e and
// 0x005265e8 push; 0x005265e8 passes its own this, which is not read here.
short fn_00524c17(short a, short b, int* c);

// FUNCTION: STARFLEETOP 0x00527417
short tRealitiveFlightPath::fn_00527417(short a, short b, int* c)
{
	return abs(fn_00524c17(a, b, c));
}

#include "unsorted/fn_00527a2c_Holder.h"
#include "unsorted/fn_0052635d_Type.h"
#include "unsorted/fn_0052645c_Type.h"

// The closest approach of the two ships along the path: its time and its distance.
// FUNCTION: STARFLEETOP 0x00527437
void tRealitiveFlightPath::fn_00527437(float &a, float &b)
{
	struct
	{
		float distance;
		float time;
	} approaches[24];
	unsigned char count = 0;
	float elapsed = 0.0f;
	for (int i = 0; i < field_34; i++)
	{
		float time = Cosine(m898[i].m4) * m898[i].m0 / field_38[i].field_14;
		if (time > 0.0f && time <= field_38[i].field_10)
		{
			approaches[count].distance = Sine(m898[i].m4) * m898[i].m0;
			approaches[count].time = time + elapsed;
			count++;
		}
		else
		{
			tPoint3 offset = m889 - ((fn_00527a2c_Holder*)&field_38[i])->fn_00527a2c();
			approaches[count].distance = offset.mLength();
			approaches[count].time = elapsed + field_38[i].field_10;
			count++;
		}
		elapsed += field_38[i].field_10;
	}
	unsigned char closest = 0;
	for (int j = 1; j < count; j++)
	{
		if (approaches[j].distance < approaches[closest].distance)
		{
			closest = j;
		}
	}
	a = approaches[closest].time;
	b = approaches[closest].distance;
}

// FUNCTION: STARFLEETOP 0x00527570
float tRealitiveFlightPath::fn_00527570(float &a)
{
	float start = 0.0f;
	if (&a)
	{
		start = a;
	}
	char index = ((fn_0052635d_Type*)this)->fn_00527b1f(start, 0, 0);
	if (index == -1)
	{
		return 0.0f;
	}
	float angle = m898[index++].m4;
	if (angle > 4096.0f)
	{
		angle = abs(angle - 8192.0f);
	}
	bool ahead;
	if (angle < 2048.0f)
	{
		ahead = true;
	}
	else
	{
		ahead = false;
	}
	char change = -1;
	while (index < field_34)
	{
		if (ahead)
		{
			for (; index < field_34; index++)
			{
				float angle = m898[index].m4;
				if (angle > 4096.0f)
				{
					angle = abs(angle - 8192.0f);
				}
				if (angle > 2048.0f)
				{
					ahead = false;
					change = index;
					break;
				}
			}
		}
		else
		{
			for (; index < field_34; index++)
			{
				float angle = m898[index].m4;
				if (angle > 4096.0f)
				{
					angle = abs(angle - 8192.0f);
				}
				if (angle < 2048.0f)
				{
					ahead = true;
					change = index;
					break;
				}
			}
		}
	}
	if (!ahead && change != -1)
	{
		float time;
		float end;
		fn_00527ba5(change - 1, &time, &end);
		if (time < start)
		{
			time = start;
		}
		short bearing = kAngle90;
		float result = fn_00526514(time, &bearing);
		if (result == g_007b038c)
		{
			bearing = kAngle270;
			result = fn_00526514(time, &bearing);
			if (result == g_007b038c)
			{
				result = end;
			}
			else
			{
				result += time;
			}
		}
		else
		{
			result += time;
		}
		if (&a)
		{
			a = result;
		}
		return ((fn_0052645c_Type*)this)->fn_0052648f(result);
	}
	if (&a)
	{
		a = field_c;
	}
	tPoint3 offset = m889 - ((fn_00527a2c_Holder*)&field_38[field_34 - 1])->fn_00527a2c();
	return offset.mLength();
}

#include "Source/entity/entity_physical.h"
#include "unsorted/tApp3dBase.h"	// tView3D

// HYPOTHESIS: chooses which paths are drawn, one bit for each value of field_18 and 0x1ff for all;
// unsigned because it is read zero-extended.
extern unsigned short g_0096ea1c;

// Sets the colour and the model matrix for drawing the path; false when it is not to be drawn.
// FUNCTION: STARFLEETOP 0x005277b0
bool tRealitiveFlightPath::vfunction1(class tView3D* view)
{
	if (field_34 <= 0)
	{
		return false;
	}
	switch (g_0096ea1c)
	{
	case 0x1ff:
		break;
	case 0x20:
		if (field_18 != 4)
			return false;
		break;
	case 8:
		if (field_18 != 0)
			return false;
		break;
	case 4:
		if (field_18 != 3)
			return false;
		break;
	case 2:
		if (field_18 != 2)
			return false;
		break;
	case 1:
		if (field_18 != 1)
			return false;
		break;
	default:
		return false;
	}
	float red;
	float green;
	float blue;
	switch (field_18)
	{
	case 0:
		red = 0.5f;
		green = 0.5f;
		blue = 0.5f;
		break;
	case 1:
		red = 0.0f;
		green = 0.0f;
		blue = 0.5f;
		break;
	case 2:
		red = 0.0f;
		green = 0.5f;
		blue = 0.0f;
		break;
	case 3:
		red = 0.5f;
		green = 0.0f;
		blue = 0.0f;
		break;
	case 4:
		red = 0.5f;
		green = 0.5f;
		blue = 0.0f;
		break;
	}
	view->mVtxColor(red, green, blue);
	tMatrix matrix;
	if (m888)
	{
		tPhysicalEntity* entity = (tPhysicalEntity*)((tEntityMgr*)&gObject_008e1060)->fn_004249d3(m87c);
		matrix = *entity->fn_00413b34(false);
		matrix.mRotX(-0x800);
	}
	view->mSetModelMtx(matrix);
	return true;
}
