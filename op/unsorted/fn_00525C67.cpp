//	fn_00525C67.cpp: the formation offset function at 0x00525c67; the original file is unknown.
// Unit:      unsorted/fn_00525C67.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00525c44
void fn_00525c44()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x00525c55
tMatrix g_0096eb88;

// Moves a point from the leader's place in a formation to that of the ship with the given index.
// HYPOTHESIS: param_1 is the formation's shape, param_2 its side (0, 1 for both, 2), param_6 the
// number of ships, param_7 the heading, param_8 and param_9 the spacing. The code reads param_6,
// param_8 and param_9 as unsigned 16-bit values; the types are those the caller 0x005252b0 uses.
// MATCH-ONLY: in case 0 of shapes 2 and 3 the (float) cast on the sign, and in shape 2 the local
// "offset", decide where the compiler schedules one integer move among the x87 instructions.
// FUNCTION: STARFLEETOP 0x00525c67
void fn_00525c67(int param_1, int param_2, unsigned short param_3, tPoint3 *param_4, unsigned short param_5,
	int param_6, short param_7, short param_8, short param_9)
{
	if (param_3 == param_5)
		return;

	if (param_5 != 0) {
		tPoint3 leader(0.0f, 0.0f, 0.0f);
		fn_00525c67(param_1, param_2, param_5, &leader, 0, param_6, param_7, param_8, param_9);
		*param_4 -= leader;
	}

	float x = (unsigned short)param_8 * param_3;
	float y = 0.0f;

	switch (param_1) {
	case 1:
		switch (param_2) {
		case 0:
			x = 0.0f;
			y = -((unsigned short)param_9 * param_3);
			break;
		case 1:
			{
				double sign = (param_3 & 1) ? 1.0 : -1.0;
				x = 0.0f;
				y = sign;
				y *= (param_3 + 1) / 2 * (unsigned short)param_9;
			}
			break;
		case 2:
			x = 0.0f;
			y = (unsigned short)param_9 * param_3;
			break;
		}
		break;
	case 2:
		switch (param_2) {
		case 0:
			{
				float offset = (float)((param_3 & 1) ? 1.0 : -1.0) * ((param_3 + 1) / 2 * (unsigned short)param_8);
				x = offset;
				y = -((param_3 + 1) / 2 * (unsigned short)param_9);
			}
			break;
		case 1:
			{
				unsigned short half = (unsigned short)param_6 >> 1;
				if (param_3 <= half) {
					x = (unsigned short)param_8 * param_3;
					y = (unsigned short)param_9 * param_3;
				}
				else {
					x = (unsigned short)param_8 * param_3;
					y = (half * 2 - param_3) * (unsigned short)param_9;
				}
			}
			break;
		case 2:
			{
				unsigned short half = (unsigned short)param_6 >> 1;
				if (param_3 <= half) {
					x = -((unsigned short)param_8 * param_3);
					y = (unsigned short)param_9 * param_3;
				}
				else {
					x = -((unsigned short)param_8 * param_3);
					y = (half * 2 - param_3) * (unsigned short)param_9;
				}
			}
			break;
		}
		break;
	case 3:
		switch (param_2) {
		case 0:
			x = (float)((param_3 & 1) ? 1.0 : -1.0) * ((param_3 + 1) / 2 * (unsigned short)param_8);
			y = (param_3 + 1) / 2 * (unsigned short)param_9;
			break;
		case 1:
			{
				unsigned short half = (unsigned short)param_6 >> 1;
				if (param_3 <= half) {
					x = (unsigned short)param_8 * param_3;
					y = -((unsigned short)param_9 * param_3);
				}
				else {
					x = (unsigned short)param_8 * param_3;
					y = -((half * 2 - param_3) * (unsigned short)param_9);
				}
			}
			break;
		case 2:
			{
				unsigned short half = (unsigned short)param_6 >> 1;
				if (param_3 <= half) {
					x = -((unsigned short)param_8 * param_3);
					y = -((unsigned short)param_9 * param_3);
				}
				else {
					x = -((unsigned short)param_8 * param_3);
					y = -((half * 2 - param_3) * (unsigned short)param_9);
				}
			}
			break;
		}
		break;
	case 4:
	case 5:
		{
			float dx, dy;
			switch (param_2) {
			case 0:
				dx = (unsigned short)param_8 * param_3;
				dy = (unsigned short)param_9 * param_3;
				break;
			case 1:
				dx = (param_3 & 1) ? 1.0 : -1.0;
				dx *= (param_3 + 1) / 2 * (unsigned short)param_8;
				dy = (param_3 & 1) ? 1.0 : -1.0;
				dy *= (param_3 + 1) / 2 * (unsigned short)param_9;
				break;
			case 2:
				dx = -((unsigned short)param_8 * param_3);
				dy = -((unsigned short)param_9 * param_3);
				break;
			}
			if (param_1 == 5) {
				x = dx;
				y = -dy;
			}
			else {
				x = -dx;
				y = -dy;
			}
		}
		break;
	default:
		switch (param_2) {
		case 0:
			x = (unsigned short)param_8 * param_3;
			y = 0.0f;
			break;
		case 1:
			x = (param_3 & 1) ? 1.0 : -1.0;
			x *= (param_3 + 1) / 2 * (unsigned short)param_8;
			y = 0.0f;
			break;
		case 2:
			x = -((unsigned short)param_8 * param_3);
			y = 0.0f;
			break;
		}
		break;
	}

	tAngle angle = param_7 + kAngle270;
	param_4->x += Cosine(angle) * x + Sine(param_7 + kAngle90) * y;
	param_4->y += Sine(angle) * x + Cosine(angle) * y;
}
