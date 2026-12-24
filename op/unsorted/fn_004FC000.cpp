// Unit:      unsorted/fn_004FC000.cpp
// Functions: 0x004fc09b to 0x004fc261, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHypermass.h"
#include <math.h>

// Defined in unsorted/fn_004FA000.cpp.
extern const float g_007aa550;
extern const float g_007aa554;
extern const float g_007aa558;
extern const float g_007aa55c;
extern const float g_007aa560;
extern tPoint3 g_00946158;
extern float g_0092f61c;
extern "C" double fn_00737fa4(double);

// The N = 36 instance of 0x004fa526 (row stride 36 cells).
// FUNCTION: STARFLEETOP 0x004fc09b
template<>
tPoint3 tHypermass<36>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 36 + param_3][3] - 2.0f;
	return p;
}

// The N = 36 instance of 0x004fa58f (row stride 36 cells).
// FUNCTION: STARFLEETOP 0x004fc104
template<>
tPoint2 tHypermass<36>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	float x = ((int) param_3 - n * 0.5f) * field_10;
	x *= g_007aa558;
	float y = ((int) param_2 - n * 0.5f) * field_10;
	y *= g_007aa55c;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	float s = (float) sin(field_1c[param_2 * 36 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 36 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = y * s + x * c;
	return p;
}

// The N = 36 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fc1d7
template<>
tPoint3 tHypermass<36>::fn_004fa662(float param_2, char param_3)
{
	float d = param_2 - g_007aa560;
	if (d >= 1.0f)
		param_2 = 1.0f - d * field_18;
	else
		param_2 = d;
	if (param_2 < 0.0f)
		param_2 = 0.0f;
	else if (param_2 > 1.0f)
		param_2 = 1.0f;
	if (param_3)
		return tPoint3(g_00946158.x * param_2, g_00946158.y * param_2, g_00946158.z * param_2);
	else
		return tPoint3(param_2, param_2, param_2);
}
