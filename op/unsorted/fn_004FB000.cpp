// Unit:      unsorted/fn_004FB000.cpp
// Functions: 0x004fb013 to 0x004fbdcc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_spark_members
#include "unsorted/tHypermass.h"
#include <math.h>

extern float g_0092f61c;
// Defined in unsorted/fn_004FA000.cpp.
extern const float g_007aa550;
extern const float g_007aa554;
extern const float g_007aa558;
extern const float g_007aa55c;
extern const float g_007aa560;
extern tPoint3 g_00946158;

// The C runtime's pow by its use here, still unnamed in the symbol table.
extern "C" double fn_00739769(double, double);
extern "C" double fn_00737fa4(double);
// Set once the N = 20 grid is built.
extern unsigned char g_009461b8;

// The N = 20 instance of 0x004fa6ec (row stride 20 cells).
// FUNCTION: STARFLEETOP 0x004fb013
template<>
void tHypermass<20>::fn_004fa6ec()
{
	if (!g_009461b8)
	{
		int row, col;
		for (row = 1; row < field_04 - 1; row++)
		{
			for (col = 1; col < field_04 - 1; col++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (col - half);
				int dy = (int) (row - half);
				field_1c[row * 20 + col][3] = field_14 / fn_00739769(2.71828182845904, (dy * dy + dx * dx) / field_0c);
			}
		}
		for (int i = 0; i < field_04; i++)
		{
			field_1c[i * 20][3] = 0.0f;
			field_1c[i * 20 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 20 + i][3] = 0.0f;
		}
		for (row = 0; row < field_04; row++)
		{
			for (col = 0; col < field_04; col++)
			{
				// The cell, then its neighbours above, right, below and left.
				tPoint3 p[5] =
				{
					fn_004fa526(row, col),
					fn_004fa526(row - 1, col),
					fn_004fa526(row, col + 1),
					fn_004fa526(row + 1, col),
					fn_004fa526(row, col - 1)
				};
				tPoint3 n[4] =
				{
					(p[1] - p[0]) % (p[2] - p[0]),
					(p[2] - p[0]) % (p[3] - p[0]),
					(p[3] - p[0]) % (p[4] - p[0]),
					(p[4] - p[0]) % (p[1] - p[0])
				};
				tPoint3 &normal = *(tPoint3 *)field_1c[row * 20 + col];
				normal.mSet(0.0f, 0.0f, 0.0f);
				for (int k = 0; k < 4; k++)
				{
					n[k].mNormalize();
					normal += n[k];
				}
				normal /= 4.0f;
			}
		}
	}
	g_009461b8 = 1;
}

// The N = 24 instance of 0x004fa526 (row stride 24 cells).
// FUNCTION: STARFLEETOP 0x004fb2e3
template<>
tPoint3 tHypermass<24>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 24 + param_3][3] - 2.0f;
	return p;
}

// The N = 24 instance of 0x004fa58f (row stride 24 cells).
// HYPOTHESIS: the type of s, as in 0x004fb7df. Only the products x * s and y * s differ: the
// original loads x and y first, this loads s.
// FUNCTION: STARFLEETOP 0x004fb34c
template<>
tPoint2 tHypermass<24>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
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
	float s = (float) sin(field_1c[param_2 * 24 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 24 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = y * s + x * c;
	return p;
}

// The N = 24 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fb41f
template<>
tPoint3 tHypermass<24>::fn_004fa662(float param_2, char param_3)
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

// Set once the N = 24 grid is built.
extern unsigned char g_009461bc;

// The N = 24 instance of 0x004fa6ec (row stride 24 cells).
// FUNCTION: STARFLEETOP 0x004fb4a9
template<>
void tHypermass<24>::fn_004fa6ec()
{
	if (!g_009461bc)
	{
		int row, col;
		for (row = 1; row < field_04 - 1; row++)
		{
			for (col = 1; col < field_04 - 1; col++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (col - half);
				int dy = (int) (row - half);
				field_1c[row * 24 + col][3] = field_14 / fn_00739769(2.71828182845904, (dy * dy + dx * dx) / field_0c);
			}
		}
		for (int i = 0; i < field_04; i++)
		{
			field_1c[i * 24][3] = 0.0f;
			field_1c[i * 24 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 24 + i][3] = 0.0f;
		}
		for (row = 0; row < field_04; row++)
		{
			for (col = 0; col < field_04; col++)
			{
				// The cell, then its neighbours above, right, below and left.
				tPoint3 p[5] =
				{
					fn_004fa526(row, col),
					fn_004fa526(row - 1, col),
					fn_004fa526(row, col + 1),
					fn_004fa526(row + 1, col),
					fn_004fa526(row, col - 1)
				};
				tPoint3 n[4] =
				{
					(p[1] - p[0]) % (p[2] - p[0]),
					(p[2] - p[0]) % (p[3] - p[0]),
					(p[3] - p[0]) % (p[4] - p[0]),
					(p[4] - p[0]) % (p[1] - p[0])
				};
				tPoint3 &normal = *(tPoint3 *)field_1c[row * 24 + col];
				normal.mSet(0.0f, 0.0f, 0.0f);
				for (int k = 0; k < 4; k++)
				{
					n[k].mNormalize();
					normal += n[k];
				}
				normal /= 4.0f;
			}
		}
	}
	g_009461bc = 1;
}

// The N = 28 instance of 0x004fa526 (row stride 28 cells).
// FUNCTION: STARFLEETOP 0x004fb779
template<>
tPoint3 tHypermass<28>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 28 + param_3][3] - 2.0f;
	return p;
}

// The N = 28 instance of 0x004fa58f (row stride 28 cells).
// HYPOTHESIS: the type of s. Only the products x * s and y * s differ: the original loads x and y
// first, this loads s. A double s gives the original's order, but spills s as eight bytes.
// FUNCTION: STARFLEETOP 0x004fb7df
template<>
tPoint2 tHypermass<28>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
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
	float s = (float) sin(field_1c[param_2 * 28 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 28 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = y * s + x * c;
	return p;
}

// The N = 28 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fb8b1
template<>
tPoint3 tHypermass<28>::fn_004fa662(float param_2, char param_3)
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

// Set once the N = 28 grid is built.
extern unsigned char g_009461c0;

// The N = 28 instance of 0x004fa6ec (row stride 28 cells).
// FUNCTION: STARFLEETOP 0x004fb93b
template<>
void tHypermass<28>::fn_004fa6ec()
{
	if (!g_009461c0)
	{
		int row, col;
		for (row = 1; row < field_04 - 1; row++)
		{
			for (col = 1; col < field_04 - 1; col++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (col - half);
				int dy = (int) (row - half);
				field_1c[row * 28 + col][3] = field_14 / fn_00739769(2.71828182845904, (dy * dy + dx * dx) / field_0c);
			}
		}
		for (int i = 0; i < field_04; i++)
		{
			field_1c[i * 28][3] = 0.0f;
			field_1c[i * 28 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 28 + i][3] = 0.0f;
		}
		for (row = 0; row < field_04; row++)
		{
			for (col = 0; col < field_04; col++)
			{
				// The cell, then its neighbours above, right, below and left.
				tPoint3 p[5] =
				{
					fn_004fa526(row, col),
					fn_004fa526(row - 1, col),
					fn_004fa526(row, col + 1),
					fn_004fa526(row + 1, col),
					fn_004fa526(row, col - 1)
				};
				tPoint3 n[4] =
				{
					(p[1] - p[0]) % (p[2] - p[0]),
					(p[2] - p[0]) % (p[3] - p[0]),
					(p[3] - p[0]) % (p[4] - p[0]),
					(p[4] - p[0]) % (p[1] - p[0])
				};
				tPoint3 &normal = *(tPoint3 *)field_1c[row * 28 + col];
				normal.mSet(0.0f, 0.0f, 0.0f);
				for (int k = 0; k < 4; k++)
				{
					n[k].mNormalize();
					normal += n[k];
				}
				normal /= 4.0f;
			}
		}
	}
	g_009461c0 = 1;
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

// The N = 32 instance of 0x004fa58f (row stride 32 cells).
// HYPOTHESIS: the type of s, as in 0x004fb7df. Only the products x * s and y * s differ: the
// original loads x and y first, this loads s.
// FUNCTION: STARFLEETOP 0x004fbc70
template<>
tPoint2 tHypermass<32>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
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
	float s = (float) sin(field_1c[param_2 * 32 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 32 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = y * s + x * c;
	return p;
}

// The N = 32 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004fbd42
template<>
tPoint3 tHypermass<32>::fn_004fa662(float param_2, char param_3)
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

// Set once the N = 32 grid is built.
extern unsigned char g_009461c4;

// The N = 32 instance of 0x004fa6ec (row stride 32 cells).
// FUNCTION: STARFLEETOP 0x004fbdcc
template<>
void tHypermass<32>::fn_004fa6ec()
{
	if (!g_009461c4)
	{
		int row, col;
		for (row = 1; row < field_04 - 1; row++)
		{
			for (col = 1; col < field_04 - 1; col++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (col - half);
				int dy = (int) (row - half);
				field_1c[row * 32 + col][3] = field_14 / fn_00739769(2.71828182845904, (dy * dy + dx * dx) / field_0c);
			}
		}
		for (int i = 0; i < field_04; i++)
		{
			field_1c[i * 32][3] = 0.0f;
			field_1c[i * 32 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 32 + i][3] = 0.0f;
		}
		for (row = 0; row < field_04; row++)
		{
			for (col = 0; col < field_04; col++)
			{
				// The cell, then its neighbours above, right, below and left.
				tPoint3 p[5] =
				{
					fn_004fa526(row, col),
					fn_004fa526(row - 1, col),
					fn_004fa526(row, col + 1),
					fn_004fa526(row + 1, col),
					fn_004fa526(row, col - 1)
				};
				tPoint3 n[4] =
				{
					(p[1] - p[0]) % (p[2] - p[0]),
					(p[2] - p[0]) % (p[3] - p[0]),
					(p[3] - p[0]) % (p[4] - p[0]),
					(p[4] - p[0]) % (p[1] - p[0])
				};
				tPoint3 &normal = *(tPoint3 *)field_1c[row * 32 + col];
				normal.mSet(0.0f, 0.0f, 0.0f);
				for (int k = 0; k < 4; k++)
				{
					n[k].mNormalize();
					normal += n[k];
				}
				normal /= 4.0f;
			}
		}
	}
	g_009461c4 = 1;
}
