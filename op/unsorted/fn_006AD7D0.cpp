// Unit:      unsorted/fn_006AD7D0.cpp
// Functions: 0x006ad7d0 to 0x006adf80, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tEdge.h"
#include "unsorted/tSWView3D.h"
#include "unsorted/tTexInfo.h"
#include "unsorted/tClut.h"
#include "unsorted/fn_006AF000.h"

// Added to a double, these leave its value in the low word of the sum: as a rounded integer
// (1.5 * 2^52), and as fixed point with 19 fraction bits (1.5 * 2^33).
extern const double g_007b96e0;
extern const double g_007b96e8;

// HYPOTHESIS: inline functions of this kind, names unknown: mNewRight's bytes come out only when
// both sums are made in an inlined function's own parameter.
inline long DoubleToFixed(double value)
{
	value += g_007b96e8;
	return *(long *)&value;
}

inline long DoubleToLong(double value)
{
	value += g_007b96e0;
	return *(long *)&value;
}

// FUNCTION: STARFLEETOP 0x006ad7d0
void tEdge::mNewRight()
{
	long *start = g_00c7c4b0;
	long *end = (start > g_00c7c554) ? start - 9 : g_00c7c55c;
	g_00c7c4b0 = end;

	field_0000 = ((end[1] + 0x7ffff) >> 19) - ((start[1] + 0x7ffff) >> 19);
	if (field_0000 > 0)
	{
		field_0004 = DoubleToFixed((double)(end[0] - start[0]) / (end[1] - start[1]));

		// from the vertex down to the first whole line
		long preStep = ((start[1] + 0x7ffff) & 0xfff80000) - start[1];
		if (preStep)
		{
			field_0020 = start[0] + DoubleToLong((double)field_0004 * preStep * (1.0 / 524288.0));
		}
		else
		{
			field_0020 = start[0];
		}
	}
}

// FUNCTION: STARFLEETOP 0x006ad890
void tEdge::mNewLeft()
{
	long *start = g_00c7c564;
	long *end = (start < g_00c7c55c) ? start + 9 : g_00c7c554;
	g_00c7c564 = end;

	field_0000 = ((end[1] + 0x7ffff) >> 19) - ((start[1] + 0x7ffff) >> 19);
	if (field_0000 > 0)
	{
		// HYPOTHESIS: unions; the original's frame is not aligned, as it would be for double locals.
		union {
			double d;
			long l;
		} ldxdy, ldudy, ldvdy, ldrdy, ldwdy;

		double dy = 1.0 / (end[1] - start[1]);
		ldxdy.d = (end[0] - start[0]) * dy + g_007b96e8;
		ldudy.d = (end[3] - start[3]) * dy + g_007b96e8;
		ldvdy.d = (end[4] - start[4]) * dy + g_007b96e8;
		ldrdy.d = (end[8] - start[8]) * dy + g_007b96e8;
		ldwdy.d = (end[2] - start[2]) * dy + g_007b96e8;
		field_0004 = ldxdy.l;
		field_000c = ldudy.l;
		field_0010 = ldvdy.l;
		field_0014 = ldrdy.l;
		field_0008 = ldwdy.l;

		// from the vertex down to the first whole line
		long preStep = ((start[1] + 0x7ffff) & 0xfff80000) - start[1];
		if (preStep)
		{
			union {
				double d;
				long l;
			} ddxdy, ddudy, ddvdy, ddrdy, ddwdy;

			double step = preStep;
			ddxdy.d = ldxdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0020 = start[0] + ddxdy.l;
			ddudy.d = ldudy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0024 = start[3] + ddudy.l;
			ddvdy.d = ldvdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0028 = start[4] + ddvdy.l;
			ddrdy.d = ldrdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_002c = start[8] + ddrdy.l;
			ddwdy.d = ldwdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0038 = start[2] + ddwdy.l;
		}
		else
		{
			field_0020 = start[0];
			field_0024 = start[3];
			field_0028 = start[4];
			field_002c = start[8];
			field_0038 = start[2];
		}
	}
}

// FUNCTION: STARFLEETOP 0x006ada90
void tEdge::mNewLeftRGB()
{
	long *start = g_00c7c564;
	long *end = (start < g_00c7c55c) ? start + 9 : g_00c7c554;
	g_00c7c564 = end;

	field_0000 = ((end[1] + 0x7ffff) >> 19) - ((start[1] + 0x7ffff) >> 19);
	if (field_0000 > 0)
	{
		// HYPOTHESIS: unions, as in mNewLeft.
		union {
			double d;
			long l;
		} ldxdy, ldwdy, ldrdy, ldgdy, ldbdy;

		double dy = 1.0 / (end[1] - start[1]);
		ldxdy.d = (end[0] - start[0]) * dy + g_007b96e8;
		ldwdy.d = (end[2] - start[2]) * dy + g_007b96e8;
		ldrdy.d = (end[8] - start[8]) * dy + g_007b96e8;
		ldgdy.d = (end[7] - start[7]) * dy + g_007b96e8;
		ldbdy.d = (end[6] - start[6]) * dy + g_007b96e8;
		field_0004 = ldxdy.l;
		field_0008 = ldwdy.l;
		field_0014 = ldrdy.l;
		field_0018 = ldgdy.l;
		field_001c = ldbdy.l;

		// from the vertex down to the first whole line
		long preStep = ((start[1] + 0x7ffff) & 0xfff80000) - start[1];
		if (preStep)
		{
			union {
				double d;
				long l;
			} ddxdy, ddwdy, ddrdy, ddgdy, ddbdy;

			double step = preStep;
			ddxdy.d = ldxdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0020 = start[0] + ddxdy.l;
			ddwdy.d = ldwdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0038 = start[2] + ddwdy.l;
			ddrdy.d = ldrdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_002c = start[8] + ddrdy.l;
			ddgdy.d = ldgdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0030 = start[7] + ddgdy.l;
			ddbdy.d = ldbdy.l * step * (1.0 / 524288.0) + g_007b96e0;
			field_0034 = start[6] + ddbdy.l;
		}
		else
		{
			field_0020 = start[0];
			field_0038 = start[2];
			field_002c = start[8];
			field_0030 = start[7];
			field_0034 = start[6];
		}
	}
}

// FUNCTION: STARFLEETOP 0x006adc90
unsigned char tEdge::mStepLeft()
{
	if (--field_0000 <= 0)
	{
		while (g_00c7c564 != g_00c7c424)
		{
			mNewLeft();
			if (field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	field_0020 += field_0004;
	field_0024 += field_000c;
	field_0028 += field_0010;
	field_002c += field_0014;
	field_0038 += field_0008;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006add10
unsigned char tEdge::mStepRight()
{
	if (--field_0000 <= 0)
	{
		while (g_00c7c4b0 != g_00c7c424)
		{
			mNewRight();
			if (field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	field_0020 += field_0004;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006add60
unsigned char tEdge::mStepLeftRGB()
{
	if (--field_0000 <= 0)
	{
		while (g_00c7c564 != g_00c7c424)
		{
			mNewLeftRGB();
			if (field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	field_0020 += field_0004;
	field_0038 += field_0008;
	field_002c += field_0014;
	field_0030 += field_0018;
	field_0034 += field_001c;
	return 1;
}

// FUNCTION: STARFLEETOP 0x006adde0
long tEdge::mSetVtxs()
{
	long top = g_00c7c438[0][1];
	long bottom = g_00c7c438[0][1];
	long *highest = g_00c7c438[0];
	g_00c7c424 = g_00c7c554 = g_00c7c438[0];
	g_00c7c55c = g_00c7c438[2];

	for ( long *v = g_00c7c438[1]; v <= g_00c7c438[2]; v += 9 )
	{
		if ( v[1] < top )
		{
			top = v[1];
			highest = v;
		}
		else if ( v[1] > bottom )
		{
			bottom = v[1];
			g_00c7c424 = v;
		}
	}
	g_00c7c4b0 = g_00c7c564 = highest;

	do
	{
		if ( g_00c7c4b0 == g_00c7c424 )
			return -1;
		g_00c7c510.mNewRight();
	} while ( g_00c7c510.field_0000 <= 0 );

	do
	{
		if ( g_00c7c564 == g_00c7c424 )
			return -1;
		g_00c7c3d0.mNewLeft();
	} while ( g_00c7c3d0.field_0000 <= 0 );

	return top;
}

// FUNCTION: STARFLEETOP 0x006adeb0
long tEdge::mSetVtxsRGB()
{
	long top = g_00c7c438[0][1];
	long bottom = g_00c7c438[0][1];
	long *highest = g_00c7c438[0];
	g_00c7c424 = g_00c7c554 = g_00c7c438[0];
	g_00c7c55c = g_00c7c438[2];

	for ( long *v = g_00c7c438[1]; v <= g_00c7c438[2]; v += 9 )
	{
		if ( v[1] < top )
		{
			top = v[1];
			highest = v;
		}
		else if ( v[1] > bottom )
		{
			bottom = v[1];
			g_00c7c424 = v;
		}
	}
	g_00c7c4b0 = g_00c7c564 = highest;

	do
	{
		if ( g_00c7c4b0 == g_00c7c424 )
			return -1;
		g_00c7c510.mNewRight();
	} while ( g_00c7c510.field_0000 <= 0 );

	do
	{
		if ( g_00c7c564 == g_00c7c424 )
			return -1;
		g_00c7c3d0.mNewLeftRGB();
	} while ( g_00c7c3d0.field_0000 <= 0 );

	return top;
}

// The span functions no header declares (unsorted/fn_006AE000.cpp and unsorted/fn_006B0000.cpp).
void Gouraud_Tex_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006aee70
void Flat_Tex_ColorKey( int count, unsigned short *pixels, long u, long v, long shade );    // 0x006b01c0
void Gouraud( int count, unsigned short *pixels, long r, long g, long b );    // 0x006b0320
void Flat( int count, unsigned short *pixels, unsigned long color );    // 0x006b0570
unsigned int NativeColor( unsigned long r, unsigned long g, unsigned long b );    // 0x006aedb0
// The coloured triangle with the depth test, with and without depth writes.
void fn_006b05f0();    // 0x006b05f0
void fn_006b0b60();    // 0x006b0b60

// HYPOTHESIS: the triangle rasterizer's state, as in unsorted/fn_006AE000.cpp and fn_006B1000.cpp.
extern int g_00c7c504;    // the pixels: bytes per row
extern unsigned char *g_00c7c40c;    // the first
extern int g_00c7c42c;    // the clip rectangle's right
extern int g_00c7c428;    // and bottom
extern unsigned short *g_00c7c41c;    // the depths: the first
extern int g_00c7c430;    // bytes per row
extern long g_00c7c418;    // the steps per pixel: depth
extern long g_00c7c410;    // u
extern long g_00c7c414;    // v
extern long g_00c7c3c8;    // red, or the shade
extern long g_00c7c558;    // green
extern long g_00c7c550;    // blue
extern long g_00c7c4ac;    // the texture's width
extern long g_00c7c4a8;    // and height
extern long g_00c7c4fc;    // shift from v to a texture row
extern long g_00c7c568;    // mask of the column
extern long g_00c7c420;    // mask of the row
extern unsigned char *g_00c7c50c;    // the texels, 8 bits each
extern unsigned short *g_00c7c4a4;    // the colour table, a row of 256 for each shade
extern unsigned long g_00c7c508;    // its address halved
extern bool g_00c7c500;    // the texture has a transparent texel
extern unsigned char g_00c7c560;    // the transparent texel

// HYPOTHESIS: the same unions as in mNewLeft (the original's frame is not aligned); no name is
// known.
union fn_006adf80_Sum
{
	double d;
	long l;
};

// HYPOTHESIS: the record of g_00c7c438 (unsorted/tEdge.h), under the names of its words there.
struct fn_006adf80_Point
{
	long x, y, w, u, v;
	long field_0014;
	long b, g, r;
};

// MATCH-ONLY: tEdge::mStepRight and mStepLeft where the exe holds them expanded. With the members
// themselves declared inline the compiler expands the same five calls and calls mStepLeft in
// TriangleTex, but expands both in TriangleRGB and emits no mStepRight and mStepLeftRGB.
static inline unsigned char StepRight(tEdge *edge)
{
	if (--edge->field_0000 <= 0)
	{
		while (g_00c7c4b0 != g_00c7c424)
		{
			edge->mNewRight();
			if (edge->field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	edge->field_0020 += edge->field_0004;
	return 1;
}

static inline unsigned char StepLeft(tEdge *edge)
{
	if (--edge->field_0000 <= 0)
	{
		while (g_00c7c564 != g_00c7c424)
		{
			edge->mNewLeft();
			if (edge->field_0000 > 0)
			{
				return 1;
			}
		}
		return 0;
	}
	edge->field_0020 += edge->field_0004;
	edge->field_0024 += edge->field_000c;
	edge->field_0028 += edge->field_0010;
	edge->field_002c += edge->field_0014;
	edge->field_0038 += edge->field_0008;
	return 1;
}

// HYPOTHESIS: the four functions below are inline in the original, names unknown: the exe calls
// their two siblings 0x006b05f0 and 0x006b0b60 in the same places.
static inline void TriangleTexZTestZWrite()
{
	long top = tEdge::mSetVtxs();
	if (top < 0)
		return;

	long first = (top + 0x7ffff) >> 19;
	unsigned char *dst = g_00c7c40c + first * g_00c7c504;
	unsigned char *zbuf = (unsigned char *)g_00c7c41c + first * g_00c7c430;
	bool gouraud = g_00c7c3c8 != 0;
	for (long y = first; y < g_00c7c428; y++)
	{
		long x = (g_00c7c3d0.field_0020 + 0x7ffff) >> 19;
		long end = (g_00c7c510.field_0020 + 0x7ffff) >> 19;
		if (x < 0)
			x = 0;
		if (end > g_00c7c42c)
			end = g_00c7c42c;
		long count = end - x;
		if (count > 0)
		{
			// from the edge to the first whole pixel
			long preStep = (x << 19) - g_00c7c3d0.field_0020;
			long w = g_00c7c3d0.field_0038;
			long u = g_00c7c3d0.field_0024;
			long v = g_00c7c3d0.field_0028;
			long r = g_00c7c3d0.field_002c;
			if (preStep)
			{
				double step = preStep;
				fn_006adf80_Sum dw, du, dv, dr;
				dw.d = g_00c7c418 * step * (1.0 / 524288.0) + g_007b96e0;
				w = g_00c7c3d0.field_0038 + dw.l;
				du.d = g_00c7c410 * step * (1.0 / 524288.0) + g_007b96e0;
				u = g_00c7c3d0.field_0024 + du.l;
				dv.d = g_00c7c414 * step * (1.0 / 524288.0) + g_007b96e0;
				v = g_00c7c3d0.field_0028 + dv.l;
				dr.d = g_00c7c3c8 * step * (1.0 / 524288.0) + g_007b96e0;
				r = g_00c7c3d0.field_002c + dr.l;
			}
			if (g_00c7c500)
			{
				if (gouraud)
					Gouraud_Tex_ColorKey_ZTest_ZWrite(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, r);
				else
					Flat_Tex_ColorKey_ZTest_ZWrite(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, (r >> 11) & 0xff00);
			}
			else
			{
				if (gouraud)
					Gouraud_Tex_ZTest_ZWrite(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, r);
				else
					Flat_Tex_ZTest_ZWrite(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, (r >> 11) & 0xff00);
			}
		}
		dst += g_00c7c504;
		zbuf += g_00c7c430;
		if (!StepRight(&g_00c7c510))
			return;
		if (!StepLeft(&g_00c7c3d0))
			return;
	}
}

static inline void TriangleTexZTest()
{
	long top = tEdge::mSetVtxs();
	if (top < 0)
		return;

	long first = (top + 0x7ffff) >> 19;
	unsigned char *dst = g_00c7c40c + first * g_00c7c504;
	unsigned char *zbuf = (unsigned char *)g_00c7c41c + first * g_00c7c430;
	bool gouraud = g_00c7c3c8 != 0;
	for (long y = first; y < g_00c7c428; y++)
	{
		long x = (g_00c7c3d0.field_0020 + 0x7ffff) >> 19;
		long end = (g_00c7c510.field_0020 + 0x7ffff) >> 19;
		if (x < 0)
			x = 0;
		if (end > g_00c7c42c)
			end = g_00c7c42c;
		long count = end - x;
		if (count > 0)
		{
			// from the edge to the first whole pixel
			long preStep = (x << 19) - g_00c7c3d0.field_0020;
			long w = g_00c7c3d0.field_0038;
			long u = g_00c7c3d0.field_0024;
			long v = g_00c7c3d0.field_0028;
			long r = g_00c7c3d0.field_002c;
			if (preStep)
			{
				double step = preStep;
				fn_006adf80_Sum dw, du, dv, dr;
				dw.d = g_00c7c418 * step * (1.0 / 524288.0) + g_007b96e0;
				w = g_00c7c3d0.field_0038 + dw.l;
				du.d = g_00c7c410 * step * (1.0 / 524288.0) + g_007b96e0;
				u = g_00c7c3d0.field_0024 + du.l;
				dv.d = g_00c7c414 * step * (1.0 / 524288.0) + g_007b96e0;
				v = g_00c7c3d0.field_0028 + dv.l;
				dr.d = g_00c7c3c8 * step * (1.0 / 524288.0) + g_007b96e0;
				r = g_00c7c3d0.field_002c + dr.l;
			}
			if (g_00c7c500)
			{
				if (gouraud)
					Gouraud_Tex_ColorKey_ZTest(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, r);
				else
					Flat_Tex_ColorKey_ZTest(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, (r >> 11) & 0xff00);
			}
			else
			{
				if (gouraud)
					Gouraud_Tex_ZTest(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, r);
				else
					Flat_Tex_ZTest(count, (unsigned short *)dst + x, (unsigned short *)zbuf + x, w, u, v, (r >> 11) & 0xff00);
			}
		}
		dst += g_00c7c504;
		zbuf += g_00c7c430;
		if (!StepRight(&g_00c7c510))
			return;
		if (!StepLeft(&g_00c7c3d0))
			return;
	}
}

static inline void TriangleTex()
{
	long top = tEdge::mSetVtxs();
	if (top < 0)
		return;

	long first = (top + 0x7ffff) >> 19;
	unsigned char *dst = g_00c7c40c + first * g_00c7c504;
	bool gouraud = g_00c7c3c8 != 0;
	for (long y = first; y < g_00c7c428; y++)
	{
		long x = (g_00c7c3d0.field_0020 + 0x7ffff) >> 19;
		long end = (g_00c7c510.field_0020 + 0x7ffff) >> 19;
		if (x < 0)
			x = 0;
		if (end > g_00c7c42c)
			end = g_00c7c42c;
		long count = end - x;
		if (count > 0)
		{
			// from the edge to the first whole pixel
			long preStep = (x << 19) - g_00c7c3d0.field_0020;
			long u = g_00c7c3d0.field_0024;
			long v = g_00c7c3d0.field_0028;
			long r = g_00c7c3d0.field_002c;
			if (preStep)
			{
				double step = preStep;
				fn_006adf80_Sum du, dv, dr;
				du.d = g_00c7c410 * step * (1.0 / 524288.0) + g_007b96e0;
				u = g_00c7c3d0.field_0024 + du.l;
				dv.d = g_00c7c414 * step * (1.0 / 524288.0) + g_007b96e0;
				v = g_00c7c3d0.field_0028 + dv.l;
				dr.d = g_00c7c3c8 * step * (1.0 / 524288.0) + g_007b96e0;
				r = g_00c7c3d0.field_002c + dr.l;
			}
			if (g_00c7c500)
			{
				if (gouraud)
					Gouraud_Tex_ColorKey(count, (unsigned short *)dst + x, u, v, r);
				else
					Flat_Tex_ColorKey(count, (unsigned short *)dst + x, u, v, (r >> 11) & 0xff00);
			}
			else
			{
				if (gouraud)
					Gouraud_Tex(count, (unsigned short *)dst + x, u, v, r);
				else
					Flat_Tex(count, (unsigned short *)dst + x, u, v, (r >> 11) & 0xff00);
			}
		}
		dst += g_00c7c504;
		if (!StepRight(&g_00c7c510))
			return;
		if (!g_00c7c3d0.mStepLeft())
			return;
	}
}

// MATCH-ONLY: __forceinline; as a plain inline function the compiler calls it.
static __forceinline void TriangleRGB()
{
	long top = tEdge::mSetVtxsRGB();
	if (top < 0)
		return;

	long first = (top + 0x7ffff) >> 19;
	unsigned char *dst = g_00c7c40c + first * g_00c7c504;
	bool gouraud = g_00c7c3c8 || g_00c7c558 || g_00c7c550;
	unsigned long color;
	if (!gouraud)
	{
		color =NativeColor((unsigned long)g_00c7c3d0.field_002c >> 19, (unsigned long)g_00c7c3d0.field_0030 >> 19, (unsigned long)g_00c7c3d0.field_0034 >> 19);
	}
	for (long y = first; y < g_00c7c428; y++)
	{
		long x = (g_00c7c3d0.field_0020 + 0x7ffff) >> 19;
		long end = (g_00c7c510.field_0020 + 0x7ffff) >> 19;
		if (x < 0)
			x = 0;
		if (end > g_00c7c42c)
			end = g_00c7c42c;
		long count = end - x;
		if (count > 0)
		{
			if (gouraud)
			{
				// from the edge to the first whole pixel
				long preStep = (x << 19) - g_00c7c3d0.field_0020;
				long r = g_00c7c3d0.field_002c;
				long g = g_00c7c3d0.field_0030;
				long b = g_00c7c3d0.field_0034;
				if (preStep)
				{
					double step = preStep;
					fn_006adf80_Sum dr, dg, db;
					dr.d = g_00c7c3c8 * step * (1.0 / 524288.0) + g_007b96e0;
					r = g_00c7c3d0.field_002c + dr.l;
					dg.d = g_00c7c558 * step * (1.0 / 524288.0) + g_007b96e0;
					g = g_00c7c3d0.field_0030 + dg.l;
					db.d = g_00c7c550 * step * (1.0 / 524288.0) + g_007b96e0;
					b = g_00c7c3d0.field_0034 + db.l;
				}
				Gouraud(count, (unsigned short *)dst + x, r, g, b);
			}
			else
			{
				Flat(count, (unsigned short *)dst + x, color);
			}
		}
		dst += g_00c7c504;
		if (!g_00c7c510.mStepRight())
			return;
		if (!g_00c7c3d0.mStepLeftRGB())
			return;
	}
}

// HYPOTHESIS: not exact by one instruction: at +0x4ce, v's step in TriangleTexZTestZWrite, the
// original adds the same two registers in the other order (lea ebp, [eax+ebx]).
// FUNCTION: STARFLEETOP 0x006adf80
void tSWView3D::mDrawTriangle(int slot, tPolyVtx &a, tPolyVtx &b, tPolyVtx &c)
{
	tTexInfo *tex = slot ? field_1f6c[slot - 1] : 0;
	if (tex)
	{
		int shift = tex->field_68;
		g_00c7c4ac = tex->field_6c;
		g_00c7c4a8 = tex->field_70;
		g_00c7c4fc = 19 - shift;
		g_00c7c568 = g_00c7c4ac - 1;
		g_00c7c420 = (g_00c7c4a8 - 1) << shift;
		g_00c7c4a4 = tex->field_78->field_0004[0];
		g_00c7c508 = (unsigned long)g_00c7c4a4 >> 1;
		g_00c7c50c = tex->field_74;
	}

	tPolyVtx *vtx[3];
	vtx[0] = &a;
	vtx[1] = &b;
	vtx[2] = &c;
	for (int i = 0; i < 3; i++)
	{
		tPolyVtx &v = *vtx[i];
		if (!(v.field_0x00 & 2))
		{
			v.field_0x00 |= 2;
			float reciprocal;
			if (v.field_0x00 & 0x10)
				reciprocal = v.field_0x20;
			else
			{
				v.field_0x00 |= 0x10;
				v.field_0x20 = reciprocal = 1.0f / v.field_0x10;
			}
			((float *)v.field_0x14)[0] = v.field_0x04 * reciprocal;
			((float *)v.field_0x14)[1] = v.field_0x08 * reciprocal;
		}
		fn_006adf80_Point &point = ((fn_006adf80_Point *)g_00c7c438)[i];
		fn_006adf80_Sum x, y, w;
		x.d = ((float *)v.field_0x14)[0] + g_007b96e8;
		point.x = x.l;
		y.d = ((float *)v.field_0x14)[1] + g_007b96e8;
		point.y = y.l;
		w.d = v.field_0x20 + g_007b96e8;
		point.w = w.l;
		if (tex)
		{
			fn_006adf80_Sum tu, tv, r;
			tu.d = g_00c7c4ac * v.field_0x2c + g_007b96e8;
			point.u = tu.l;
			tv.d = g_00c7c4a8 * v.field_0x30 + g_007b96e8;
			point.v = tv.l;
			r.d = v.field_0x34 * 31.0f + g_007b96e8;
			point.r = r.l;
		}
		else
		{
			fn_006adf80_Sum r, g, b;
			r.d = v.field_0x34 * 255.0f + g_007b96e8;
			point.r = r.l;
			g.d = v.field_0x38 * 255.0f + g_007b96e8;
			point.g = g.l;
			b.d = v.field_0x3c * 255.0f + g_007b96e8;
			point.b = b.l;
		}
	}

	const float *screenA = (float *)a.field_0x14;
	const float *screenB = (float *)b.field_0x14;
	const float *screenC = (float *)c.field_0x14;
	double dyB = screenB[1] - screenC[1];
	double dyA = screenA[1] - screenC[1];
	double area = (screenA[0] - screenC[0]) * dyB - (screenB[0] - screenC[0]) * dyA;
	if (area < 0.0)
	{
		area = 1.0 / area;
		if (tex)
		{
			fn_006adf80_Sum dudx, dvdx, drdx;
			dudx.d = ((a.field_0x2c - c.field_0x2c) * dyB - (b.field_0x2c - c.field_0x2c) * dyA) * g_00c7c4ac * area + g_007b96e8;
			dvdx.d = ((a.field_0x30 - c.field_0x30) * dyB - (b.field_0x30 - c.field_0x30) * dyA) * g_00c7c4a8 * area + g_007b96e8;
			g_00c7c410 = dudx.l;
			g_00c7c414 = dvdx.l;
			drdx.d = ((a.field_0x34 - c.field_0x34) * dyB - (b.field_0x34 - c.field_0x34) * dyA) * area * 31.0 + g_007b96e8;
			g_00c7c3c8 = drdx.l;
		}
		else
		{
			fn_006adf80_Sum drdx, dgdx, dbdx;
			drdx.d = ((a.field_0x34 - c.field_0x34) * dyB - (b.field_0x34 - c.field_0x34) * dyA) * area * 255.0 + g_007b96e8;
			dgdx.d = ((a.field_0x38 - c.field_0x38) * dyB - (b.field_0x38 - c.field_0x38) * dyA) * area * 255.0 + g_007b96e8;
			dbdx.d = ((a.field_0x3c - c.field_0x3c) * dyB - (b.field_0x3c - c.field_0x3c) * dyA) * area * 255.0 + g_007b96e8;
			g_00c7c3c8 = drdx.l;
			g_00c7c558 = dgdx.l;
			g_00c7c550 = dbdx.l;
		}
		fn_006adf80_Sum dwdx;
		dwdx.d = ((a.field_0x20 - c.field_0x20) * dyB - (b.field_0x20 - c.field_0x20) * dyA) * area + g_007b96e8;
		g_00c7c418 = dwdx.l;

		if (tex)
		{
			g_00c7c500 = tex->field_64 && field_5fc4;
			g_00c7c560 = tex->field_65;
			if (field_5fb4 && field_5fc6)
			{
				if (field_5fc5)
					TriangleTexZTestZWrite();
				else
					TriangleTexZTest();
			}
			else
				TriangleTex();
		}
		else
		{
			if (field_5fb4 && field_5fc6)
			{
				if (field_5fc5)
					fn_006b05f0();
				else
					fn_006b0b60();
			}
			else
				TriangleRGB();
		}
	}
}
