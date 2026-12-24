// Unit:      unsorted/fn_004FC000.cpp
// Functions: 0x004fc09b to 0x004fc261, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_all_members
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

extern float g_0092f61c;
extern char g_009461c8;		// set once the N = 36 grid is built
extern "C" double fn_00737fa4(double);
extern "C" double fn_00739769(double, double);	// HYPOTHESIS: the C library's pow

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
// HYPOTHESIS: s first holds half the grid, then the sine; the order of the operands in the two
// products with s shows that it is assigned before x and y.
// FUNCTION: STARFLEETOP 0x004fc104
template<>
tPoint2 tHypermass<36>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	float s = n * 0.5f;
	float x = ((int) param_3 - s) * field_10;
	x *= g_007aa558;
	float y = ((int) param_2 - s) * field_10;
	y *= g_007aa55c;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	s = (float) sin(field_1c[param_2 * 36 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 36 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = x * c + y * s;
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

// The N = 36 instance of 0x004fa6ec: fills the falloff weights, clears the border's, and
// averages the four facet normals around each cell into its first three floats.
// FUNCTION: STARFLEETOP 0x004fc261
template<>
void tHypermass<36>::fn_004fa6ec()
{
	if (!g_009461c8)
	{
		int i, j;
		for (i = 1; i < field_04 - 1; i++)
		{
			for (j = 1; j < field_04 - 1; j++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (j - half);
				int dy = (int) (i - half);
				field_1c[i * 36 + j][3] = field_14 / fn_00739769(2.71828182845904, (dx * dx + dy * dy) / field_0c);
			}
		}
		for (i = 0; i < field_04; i++)
		{
			field_1c[i * 36][3] = 0.0f;
			field_1c[i * 36 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 36 + i][3] = 0.0f;
		}
		for (i = 0; i < field_04; i++)
		{
			for (j = 0; j < field_04; j++)
			{
				// The cell itself, then its four neighbours.
				tPoint3 p[5] = {
					fn_004fa526(i, j),
					fn_004fa526(i - 1, j),
					fn_004fa526(i, j + 1),
					fn_004fa526(i + 1, j),
					fn_004fa526(i, j - 1)
				};
				tPoint3 facet[4] = {
					(p[1] - p[0]) % (p[2] - p[0]),
					(p[2] - p[0]) % (p[3] - p[0]),
					(p[3] - p[0]) % (p[4] - p[0]),
					(p[4] - p[0]) % (p[1] - p[0])
				};
				tPoint3 &normal = *(tPoint3 *) field_1c[i * 36 + j];
				normal.x = 0.0f;
				normal.y = 0.0f;
				normal.z = 0.0f;
				for (int k = 0; k < 4; k++)
				{
					facet[k].mNormalize();
					normal += facet[k];
				}
				normal /= 4.0f;
			}
		}
	}
	g_009461c8 = 1;
}
