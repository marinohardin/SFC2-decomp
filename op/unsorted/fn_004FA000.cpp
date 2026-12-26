#define tvectormath_spark_members
#include "unsorted/tHypermass.h"
#include <math.h>
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x004fa0a0
template<>
tHypermass<36>::tHypermass()
	: field_04(36), field_08(1.0f / 36), field_0c((float) sqrt(2592.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

// FUNCTION: STARFLEETOP 0x004fa0f1
template<>
void tHypermass<36>::vfunction1(int *param_1)
{
	tView3D *view = (tView3D *)param_1;

	view->mBeginPrimitive((ePrimitiveType)4);
	for (int row = 0; row < field_04 - 1; row++)
	{
		for (int col = 0; col < field_04 - 1; col++)
		{
			tPoint3 p[4] =
			{
				fn_004fa526(row, col),
				fn_004fa526(row, col + 1),
				fn_004fa526(row + 1, col),
				fn_004fa526(row + 1, col + 1)
			};
			tPoint2 t[4];
			t[0] = fn_004fa58f(row, col);
			t[1] = fn_004fa58f(row, col + 1);
			t[2] = fn_004fa58f(row + 1, col);
			t[3] = fn_004fa58f(row + 1, col + 1);
			unsigned char canBlend = view->mGetCaps() & 0x20;
			tPoint3 color = fn_004fa662(-p[0].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 36 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 36 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 36 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 36 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 36 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 36 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}

// HYPOTHESIS: a member of the N = 12 instance (row stride 12 cells); the wrap reads field_04.
// Returns the position of cell (row, column); the height lookup wraps indices past N.
// FUNCTION: STARFLEETOP 0x004fa526
template<>
tPoint3 tHypermass<12>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 12 + param_3][3] - 2.0f;
	return p;
}

extern float g_0092f61c;
extern "C" double fn_00737fa4(double);
// Four floats the original reads from this unit's constant data (values by Ghidra); the two
// equal scales sit at separate addresses, so they are named constants, not pooled literals.
// HYPOTHESIS: file-scope const floats in this order.
extern const float g_007aa550 = 0.25f;
extern const float g_007aa554 = 0.2f;
extern const float g_007aa558 = 0.046875f;
extern const float g_007aa55c = 0.046875f;
// 2.0, read by 0x004fa662 from the slot after the four above.
extern const float g_007aa560 = 2.0f;

// HYPOTHESIS: a member of the N = 12 instance, like 0x004fa526; returns cell (row, column)
// turned by an angle from its weight and the clock. s first holds half the grid, then the sine,
// as in 0x004fc104.
// FUNCTION: STARFLEETOP 0x004fa58f
template<>
tPoint2 tHypermass<12>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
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
	s = (float) sin(field_1c[param_2 * 12 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 12 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = x * c + y * s;
	return p;
}

// HYPOTHESIS: one point (a colour) in the data segment; the original scales its three members
// last first, as the arguments of an inlined setter.
extern tPoint3 g_00946158;
// A 1.0 the original reads from a shared constant slot (other units read it too), while its
// first comparison uses a pooled 1.0.

// HYPOTHESIS: a member of the N = 12 instance, like 0x004fa526; writes a grey or tinted
// brightness from a distance, clamped to [0, 1].
// FUNCTION: STARFLEETOP 0x004fa662
template<>
tPoint3 tHypermass<12>::fn_004fa662(float param_2, char param_3)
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

// The C runtime's pow by its use here, still unnamed in the symbol table.
extern "C" double fn_00739769(double, double);
// Set once the N = 12 grid is built.
extern unsigned char g_009461b0;

// Builds the grid once: a falloff weight per cell, zero along the four edges, then each cell's
// normal as the mean of the normals of the four triangles around it.
// FUNCTION: STARFLEETOP 0x004fa6ec
template<>
void tHypermass<12>::fn_004fa6ec()
{
	if (!g_009461b0)
	{
		int row, col;
		for (row = 1; row < field_04 - 1; row++)
		{
			for (col = 1; col < field_04 - 1; col++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (col - half);
				int dy = (int) (row - half);
				field_1c[row * 12 + col][3] = field_14 / fn_00739769(2.71828182845904, (dy * dy + dx * dx) / field_0c);
			}
		}
		for (int i = 0; i < field_04; i++)
		{
			field_1c[i * 12][3] = 0.0f;
			field_1c[i * 12 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 12 + i][3] = 0.0f;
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
				tPoint3 &normal = *(tPoint3 *)field_1c[row * 12 + col];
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
	g_009461b0 = 1;
}

// The N = 16 instance of 0x004fa526 (row stride 16 cells).
// FUNCTION: STARFLEETOP 0x004fa9bc
template<>
tPoint3 tHypermass<16>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 16 + param_3][3] - 2.0f;
	return p;
}

// The N = 16 instance of 0x004fa58f (row stride 16 cells).
// FUNCTION: STARFLEETOP 0x004faa22
template<>
tPoint2 tHypermass<16>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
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
	s = (float) sin(field_1c[param_2 * 16 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 16 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = x * c + y * s;
	return p;
}

// The N = 16 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004faaf4
template<>
tPoint3 tHypermass<16>::fn_004fa662(float param_2, char param_3)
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

// Set once the N = 16 grid is built.
extern unsigned char g_009461b4;

// The N = 16 instance of 0x004fa6ec (row stride 16 cells).
// FUNCTION: STARFLEETOP 0x004fab7e
template<>
void tHypermass<16>::fn_004fa6ec()
{
	if (!g_009461b4)
	{
		int row, col;
		for (row = 1; row < field_04 - 1; row++)
		{
			for (col = 1; col < field_04 - 1; col++)
			{
				float half = field_04 * 0.5f;
				int dx = (int) (col - half);
				int dy = (int) (row - half);
				field_1c[row * 16 + col][3] = field_14 / fn_00739769(2.71828182845904, (dy * dy + dx * dx) / field_0c);
			}
		}
		for (int i = 0; i < field_04; i++)
		{
			field_1c[i * 16][3] = 0.0f;
			field_1c[i * 16 + field_04 - 1][3] = 0.0f;
			field_1c[i][3] = 0.0f;
			field_1c[(field_04 - 1) * 16 + i][3] = 0.0f;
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
				tPoint3 &normal = *(tPoint3 *)field_1c[row * 16 + col];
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
	g_009461b4 = 1;
}

// The N = 20 instance of 0x004fa526 (row stride 20 cells).
// FUNCTION: STARFLEETOP 0x004fae4d
template<>
tPoint3 tHypermass<20>::fn_004fa526(unsigned int param_2, unsigned int param_3)
{
	int n = field_04;
	tPoint3 p;
	p.x = ((int) param_3 - n * 0.5f) * field_10;
	p.y = ((int) param_2 - n * 0.5f) * field_10;
	if (param_2 >= n)
		param_2 -= n;
	if (param_3 >= n)
		param_3 -= n;
	p.z = -field_1c[param_2 * 20 + param_3][3] - 2.0f;
	return p;
}

// The N = 20 instance of 0x004fa58f (row stride 20 cells).
// FUNCTION: STARFLEETOP 0x004faeb6
template<>
tPoint2 tHypermass<20>::fn_004fa58f(unsigned int param_2, unsigned int param_3)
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
	s = (float) sin(field_1c[param_2 * 20 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	double c = fn_00737fa4(field_1c[param_2 * 20 + param_3][3] * g_007aa554 + g_0092f61c * g_007aa550);
	tPoint2 p;
	p.x = x * s - y * c;
	p.y = x * c + y * s;
	return p;
}

// The N = 20 instance of 0x004fa662.
// FUNCTION: STARFLEETOP 0x004faf89
template<>
tPoint3 tHypermass<20>::fn_004fa662(float param_2, char param_3)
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
