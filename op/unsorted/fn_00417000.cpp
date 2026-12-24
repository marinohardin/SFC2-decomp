// Unit:      unsorted/fn_00417000.cpp
// Functions: 0x00417582 to 0x00417ee8, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"

// HYPOTHESIS: turns three angles by the ship's rates (30 steps to the unit of time), up to their
// targets. The first block stores its target in the second value, as the original does.
// FUNCTION: STARFLEETOP 0x00417582
void tEntityShip::fn_00417582(short *param_1, short *param_2, short *param_3, float param_4)
{
	if (field_948[0] != field_948[1])
	{
		float delta = param_4 * field_948[6] * 30.0f;
		if (field_948[6] >= 0.0f && delta + field_948[0] > field_948[1])
		{
			delta = field_948[1] - field_948[0];
			field_948[2] = field_948[1];
		}
		else if (field_948[6] < 0.0f && delta + field_948[0] < field_948[1])
		{
			delta = field_948[1] + field_948[0];
			field_948[0] = field_948[1];
		}
		else
			field_948[0] += delta;
		*param_1 += delta;
	}
	if (field_948[2] != field_948[3])
	{
		float delta = param_4 * field_948[7] * 30.0f;
		if (field_948[7] >= 0.0f && delta + field_948[2] >= field_948[3])
		{
			delta = field_948[3] - field_948[2];
			field_948[2] = field_948[3];
		}
		else if (field_948[7] < 0.0f && delta + field_948[2] <= field_948[3])
		{
			delta = field_948[3] + field_948[2];
			field_948[2] = field_948[3];
		}
		else
			field_948[2] += delta;
		*param_2 += delta;
	}
	if (field_948[4] != field_948[5])
	{
		float delta = param_4 * field_948[8] * 30.0f;
		if (field_948[8] >= 0.0f && delta + field_948[4] > field_948[5])
		{
			delta = field_948[5] - field_948[4];
			field_948[4] = field_948[5];
		}
		else if (field_948[8] < 0.0f && delta + field_948[4] < field_948[5])
		{
			delta = field_948[5] + field_948[4];
			field_948[4] = field_948[5];
		}
		else
			field_948[4] += delta;
		*param_3 += delta;
	}
}

// HYPOTHESIS: keeps the current position as the last one and moves the entity to the point.
// FUNCTION: STARFLEETOP 0x00417d3f
void tEntity::fn_00417d3f(const tPoint3 &aPoint)
{
	fLastPos = fCurrPos;
	fCurrPos = aPoint;
}
