// Unit:      unsorted/fn_005248BF.cpp
// Functions: 0x005248bf to 0x00524c17, 8 in op/UNITS.tsv

#include "unsorted/fn_005248f5_Range.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x0052489c
void fn_0052489c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x005248ad
tMatrix g_0096eaf8;




// FUNCTION: STARFLEETOP 0x005248f5
bool fn_005248f5_Range::fn_005248f5(short value)
{
	short low = m_low;
	short high = m_high;
	if (low < high) {
		if (low <= value && value <= high)
			return true;
	} else {
		if (low <= value && value <= 0x2000)
			return true;
		if (value >= 0 && value <= high)
			return true;
	}
	return false;
}

#include "unsorted/fn_00524933.h"

// HYPOTHESIS: a float of the exe's at 0x007b0358, the value the object starts with.
extern float g_007b0358;

// FUNCTION: STARFLEETOP 0x00524933
fn_00524933::fn_00524933(fn_00524933_Entry **entries, int count)
	: field_0x0(0), field_0x4(count), field_0x8(-1)
{
	field_0x44 = g_007b0358;
	field_0x0 = new fn_00524933_Entry *[field_0x4];
	for (int i = 0; i < field_0x4; i++)
		field_0x0[i] = entries[i];
}

#include "unsorted/fn_00524986_RangeList.h"






// FUNCTION: STARFLEETOP 0x00524986
int fn_00524986_RangeList::fn_00524986(short value)
{
	value &= 0x1fff;
	int result = -1;
	for (int i = 0; i < m_count; i++) {
		if (m_ranges[i]->fn_005248f5(value)) {
			result = i;
			break;
		}
	}
	return result;
}

// HYPOTHESIS: owner of a range list at +0xa8 and a converter helper
struct fn_00528ed7_Helper {
	short fn_00528ed7(int a, int b);
};

// HYPOTHESIS: global helper object at 0x0096eca8
extern fn_00528ed7_Helper g_0096eca8;

#include "unsorted/fn_005249c5_List.h"



// FUNCTION: STARFLEETOP 0x005249c5
int fn_005249c5_List::fn_005249c5(int a, int b)
{
	return fn_00524986(g_0096eca8.fn_00528ed7(a, b));
}

#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_00514f8b_owner.h"

// FUNCTION: STARFLEETOP 0x005249e6
long fn_00524933::fn_005249e6(int aShipID, int *param, float *range)
{
	field_0x8 = aShipID;
	((fn_00514f8b_owner *)&field_0xc)->fn_00514f8b((const fn_00514f8b_owner *)param);
	int target = field_0xc.field_0x10;
	if (target == field_0x8)
		target = field_0xc.field_0x0;
	short angle = gObject_0096eca8.fn_00528ed7(field_0x8, target);
	int index = ((fn_00524986_RangeList *)this)->fn_00524986(angle);
	if (index == -1)
		return -1;
	field_0x30 = index;
	field_0x34 = 0.0f;
	field_0x38 = -1;
	field_0x3c = 0.0f;
	field_0x40 = 0;
	if (gObject_0096eca8.fn_005294dc(0.0f, field_0x8, field_0xc))
		field_0x44 = gObject_0096eca8.fn_00529512(field_0x34, (short)(angle + 0x1000), field_0x8, field_0xc);
	else
		field_0x44 = g_007b0358;
	fn_00524a9c(range);
	return field_0x30;
}

// FUNCTION: STARFLEETOP 0x00524a9c
long fn_00524933::fn_00524a9c(float *range)
{
	if (field_0x38 != -1) {
		field_0x30 = field_0x38;
		field_0x34 = field_0x3c;
	}
	int way = field_0x40;
	float step = g_007b0358;
	int next = -1;
	if (way == 0 || way == 1) {
		int i = field_0x30 - 1;
		if (i < 0)
			i = field_0x4 - 1;
		step = gObject_0096eca8.fn_00529512(field_0x34, (short)(((fn_005248f5_Range *)field_0x0[i])->m_high - 1), field_0x8, field_0xc);
		if (step != g_007b0358) {
			way = 1;
			next = i;
		}
	}
	if (field_0x40 == 0 || field_0x40 == 2) {
		int i = field_0x30 + 1;
		if (i >= field_0x4)
			i = 0;
		float up = gObject_0096eca8.fn_00529512(field_0x34, (short)(((fn_005248f5_Range *)field_0x0[i])->m_low + 1), field_0x8, field_0xc);
		if (up < step) {
			step = up;
			way = 2;
			next = i;
		}
	}
	if (field_0x44 != g_007b0358 && step + field_0x34 >= field_0x44) {
		step = field_0x44 - field_0x34;
		next = ((fn_00524986_RangeList *)this)->fn_00524986(0x1000);
		way = 0;
		field_0x44 = g_007b0358;
	}
	if (step == 0.0f)
		step += 0.00001f;
	if (step == g_007b0358) {
		field_0x38 = -1;
		field_0x3c = g_007b0358;
		*range = g_007b0358;
	} else {
		field_0x38 = next;
		field_0x3c += step;
		field_0x40 = way;
		*range = step;
	}
	return field_0x30;
}

// HYPOTHESIS: the angle from one heading up to another, on a circle of 0x2000 steps.
inline short fn_00524c17_up(short from, short to)
{
	if (from > to)
		return to - from + 0x2000;
	return to - from;
}

// HYPOTHESIS: the angle from one heading down to another.
inline short fn_00524c17_down(short from, short to)
{
	if (from > to)
		return from - to;
	return from - to + 0x2000;
}

// HYPOTHESIS: the signed turn between two headings. The last argument is the address of the way to
// turn (0 for the shorter one, which is then stored; 1 down, 2 up), or 0; its callers pass an int.
// FUNCTION: STARFLEETOP 0x00524c17
short fn_00524c17(int a, int b, int c)
{
	int *way = (int *)c;
	short result;
	a &= 0x1fff;
	b &= 0x1fff;
	if ((short)a < 0)
		a += 0x2000;
	if ((short)b < 0)
		b += 0x2000;
	if (way && *way) {
		if (*way == 2)
			return fn_00524c17_up(a, b);
		else if (*way == 1)
			return -fn_00524c17_down(a, b);
		else
			return 0;
	} else {
		short up = fn_00524c17_up(a, b);
		short down = fn_00524c17_down(a, b);
		if (up < down) {
			if (way)
				*way = 2;
			result = up;
		} else {
			if (way)
				*way = 1;
			result = -down;
		}
	}
	return result;
}
