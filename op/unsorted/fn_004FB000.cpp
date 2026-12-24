// Unit:      unsorted/fn_004FB000.cpp
// Functions: 0x004fb013 to 0x004fbdcc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHypermass.h"

// Defined in unsorted/fn_004FA000.cpp.
extern const float g_007aa560;
extern tPoint3 g_00946158;

// The N = 24 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fb41f
template<>
void tHypermass<24>::fn_004fa662(tPoint3 *param_1, float param_2, char param_3)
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
		param_1->mSet(g_00946158.x * param_2, g_00946158.y * param_2, g_00946158.z * param_2);
	else
	{
		param_1->x = param_2;
		param_1->y = param_2;
		param_1->z = param_2;
	}
}

// The N = 28 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fb8b1
template<>
void tHypermass<28>::fn_004fa662(tPoint3 *param_1, float param_2, char param_3)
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
		param_1->mSet(g_00946158.x * param_2, g_00946158.y * param_2, g_00946158.z * param_2);
	else
	{
		param_1->x = param_2;
		param_1->y = param_2;
		param_1->z = param_2;
	}
}

// The N = 32 instance of 0x004fa526 (row stride 32 cells).
// FUNCTION: STARFLEETOP 0x004fbc0a
template<>
tPoint3 tHypermass<32>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 32 + param_3][3] - 2.0f;
	return p;
}

// The N = 32 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fbd42
template<>
void tHypermass<32>::fn_004fa662(tPoint3 *param_1, float param_2, char param_3)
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
		param_1->mSet(g_00946158.x * param_2, g_00946158.y * param_2, g_00946158.z * param_2);
	else
	{
		param_1->x = param_2;
		param_1->y = param_2;
		param_1->z = param_2;
	}
}
