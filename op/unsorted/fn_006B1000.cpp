// Unit:      unsorted/fn_006B1000.cpp
// Functions: 0x006b1050 to 0x006b1ee0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TGLPIXFMT_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: fPixFmt's atexit destructor calls it
#include <math.h>
#include "unsorted/tSWView3D.h"
#include "unsorted/tClut.h"
// HYPOTHESIS: the triangle rasterizer's per-frame state, set up here and read by 0x006adf80.
extern int g_00c7c504;
extern unsigned char *g_00c7c40c;
extern int g_00c7c42c;
extern int g_00c7c428;
extern unsigned short *g_00c7c41c;
extern int g_00c7c430;
extern char g_00c7c56c;
extern unsigned long g_00c7c54c;    // the bits a sum's channels overflow into

// FUNCTION: STARFLEETOP 0x006b1050
unsigned char tSWView3D::mDrawPolygon(int a, int b, int c, unsigned char d)
{
	if (c < 0 || c >= 0x1000 || !field_5fb0)
		return false;

	g_00c7c504 = field_5fac;
	g_00c7c40c = field_5fb0;
	g_00c7c42c = field_1f54;
	g_00c7c428 = field_1f58;
	g_00c7c41c = field_5fb4;
	g_00c7c430 = field_5fb8 << 1;
	g_00c7c56c = field_0x1ed8;

	if (!d) {
		int i = 0;
		tPolyVtx *v0 = &mVtxCache[field_0x14[i++]];
		tPolyVtx *prev = &mVtxCache[field_0x14[i++]];
		do {
			tPolyVtx *cur = &mVtxCache[field_0x14[i++]];
			mDrawTriangle(c, *v0, *prev, *cur);
			prev = cur;
		} while (i < a);
	} else {
		int i = a - 1;
		tPolyVtx *v0 = &mVtxCache[field_0x14[i--]];
		tPolyVtx *prev = &mVtxCache[field_0x14[i--]];
		do {
			tPolyVtx *cur = &mVtxCache[field_0x14[i--]];
			mDrawTriangle(c, *v0, *prev, *cur);
			prev = cur;
		} while (i >= 0);
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x006b11a0
void tSWView3D::mSetPixelFormat(const tGLPixFmt &param_1)
{
	field_5f6c = param_1;
	tClut::mSetPixelFormat(field_5f6c);
	if (field_5f6c.field_0034 == 2)
		g_00c7c54c = 0x8420;
	else if (field_5f6c.field_0034 == 3)
		g_00c7c54c = 0x10820;
}

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;    // 0x007b9710

extern const double g_007b96e8;

// HYPOTHESIS: vertex flag 0x08 caches the packed colour and flag 0x02 caches the
// projected coordinates. Both depth paths use the same colour conversion.
// MATCH-ONLY: both copies of the conversion are expanded in the draw loop.
static __forceinline unsigned long PointColor(tView3DExt::tPolyVtx &v, const tGLPixFmt &fmt)
{
	if (!(v.field_0x00 & 8))
	{
		v.field_0x00 |= 8;
		union { float f; unsigned long l; short s; } r, g, b;
		r.f = v.field_0x34 * 255.0f + kFloatToInt;
		g.f = v.field_0x38 * 255.0f + kFloatToInt;
		b.f = v.field_0x3c * 255.0f + kFloatToInt;
		unsigned long color;
		if (fmt.field_0034 == 2)
			color = ((((r.s & ~7) << 5) | (g.s & ~7)) << 2) | (short)(b.s >> 3);
		else if (fmt.field_0034 == 3)
			color = ((((r.s & ~7) << 5) | (g.s & ~3)) << 3) | (short)(b.s >> 3);
		else
			color = (((b.l & 0xff) >> fmt.field_0004[2].field_0004) << fmt.field_0004[2].field_0008) |
				(((g.l & 0xff) >> fmt.field_0004[1].field_0004) << fmt.field_0004[1].field_0008) |
				(((r.l & 0xff) >> fmt.field_0004[0].field_0004) << fmt.field_0004[0].field_0008) |
				((0xffUL >> fmt.field_0004[3].field_0004) << fmt.field_0004[3].field_0008);
		*(unsigned long *)v.field_0x24 = color;
	}
	return *(unsigned long *)v.field_0x24;
}

// HYPOTHESIS: not exact by the two pixel stores: the original computes the row address in ecx
// with the surface bits in eax, and loads the colour's low word before it adds the two.
// FUNCTION: STARFLEETOP 0x006b1230
unsigned char tSWView3D::mDrawPoints(int mode, int count)
{
	if (mode)
		return false;
	const float minX = fClipMin.x;
	const float minY = fClipMin.y;
	const float maxX = fClipMax.x;
	const float maxY = fClipMax.y;
	for (int i = 0; i < count; ++i)
	{
		tPolyVtx &v = mVtxCache[i];
		float w = v.field_0x10;
		if (-w > v.field_0x0c || v.field_0x0c > w ||
			w * minX > v.field_0x04 || w * maxX < v.field_0x04 ||
			w * minY > v.field_0x08 || w * maxY < v.field_0x08)
			continue;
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
			((float *)v.field_0x14)[0] += kFloatToInt;
			((float *)v.field_0x14)[1] += kFloatToInt;
		}
		int x = *(short *)v.field_0x14;
		int y = *(short *)(v.field_0x14 + 4);
		if (x >= field_1f54 || y >= field_1f58)
			continue;
		if (field_5fb4 && field_5fc6)
		{
			union { double d; long l; } fixed;
			fixed.d = v.field_0x20 + g_007b96e8;
			unsigned long depth = fixed.l >> 3;
			unsigned short *z = (unsigned short *)((unsigned char *)field_5fb4 + field_5fc0 * y + x * 2);
			if (depth < *z)
				continue;
			if (field_5fc5)
				*z = (unsigned short)depth;
			PointColor(v, field_5f6c);
			int offset = field_5fac * y + x * 2;
			*(unsigned short *)(field_5fb0 + offset) = *(unsigned short *)v.field_0x24;
		}
		else
		{
			unsigned long color = PointColor(v, field_5f6c);
			((unsigned short *)(field_5fb0 + field_5fac * y))[x] = (unsigned short)color;
		}
	}
	return true;
}

// Draws one line: an integer error accumulator advances along the major axis, the colour is the
// first endpoint's, and the depth is interpolated from the two reciprocals of w.
// HYPOTHESIS: not exact by registers, frame slots and scheduling. x1 and y1 become the two deltas
// and then count the pixels, which the original's registers show. MATCH-ONLY: colour and depth are
// read as volatile: the original keeps both in the frame; what kept them there is not known.
// Tried, all lower: both as plain locals, as unions of integers, or through inline functions taking
// references (last is then spilled in place of y0, 16%); both as unions with a float, copied as
// floats (85.7%: last keeps its register, and the colour is read as a word as in the original, but
// the loops hold the depth in a register and spill the count); that union for the colour alone
// (86.3%). Counting up to dx and dy gives the same loops as counting them down.
// FUNCTION: STARFLEETOP 0x006b1660
unsigned char tSWView3D::mDrawLine(int mode)
{
	if (mode)
		return false;

	tPolyVtx *first = &mVtxCache[field_0x14[0]];
	tPolyVtx *last = &mVtxCache[field_0x14[1]];
	for (int i = 0; i < 2; ++i)
	{
		tPolyVtx &v = mVtxCache[field_0x14[i]];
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
			((float *)v.field_0x14)[0] += kFloatToInt;
			((float *)v.field_0x14)[1] += kFloatToInt;
		}
	}
	unsigned long color =PointColor(*first, field_5f6c);
	int x0 = *(short *)first->field_0x14;
	int y0 = *(short *)(first->field_0x14 + 4);
	int x1 = *(short *)last->field_0x14;
	int y1 = *(short *)(last->field_0x14 + 4);
	if (x0 >= field_1f54)
		x0 = field_1f54 - 1;
	if (x1 >= field_1f54)
		x1 = field_1f54 - 1;
	if (y0 >= field_1f58)
		y0 = field_1f58 - 1;
	if (y1 >= field_1f58)
		y1 = field_1f58 - 1;

	union { double d; long l; } start, end;
	start.d = first->field_0x20 + g_007b96e8;
	end.d = last->field_0x20 + g_007b96e8;
	long depth =start.l;
	x1 -= x0;
	y1 -= y0;
	if (!x1 && !y1)
		return false;
	int xStep;
	if (x1 < 0) {
		x1 = -x1;
		xStep = -1;
	} else
		xStep = 1;
	int row, zRow;
	if (y1 < 0) {
		row = -field_5fac;
		zRow = -field_5fc0;
		y1 = -y1;
	} else {
		row = field_5fac;
		zRow = field_5fc0;
	}
	unsigned char *dst = field_5fb0 + y0 * field_5fac + x0 * 2;
	if (x1 > y1)
	{
		int straight = 2 * y1;
		int error = straight - x1;
		int diagonal = error - x1;
		if (field_5fb4 && field_5fc6)
		{
			unsigned char *z = (unsigned char *)field_5fb4 + y0 * field_5fc0 + x0 * 2;
			long dz = (end.l - start.l) / x1;
			if (field_5fc5)
			{
				for (; x1 > 0; --x1)
				{
					long pixel = *(volatile long *)&depth >> 3;
					if ((unsigned long)pixel > *(unsigned short *)z) {
						*(unsigned short *)z = (unsigned short)pixel;
						*(unsigned short *)dst = *(volatile unsigned short *)&color;
					}
					z += xStep * 2;
					dst += xStep * 2;
					depth += dz;
					if (error < 0)
						error += straight;
					else {
						error += diagonal;
						dst += row;
						z += zRow;
					}
				}
			}
			else
			{
				for (; x1 > 0; --x1)
				{
					long pixel = *(volatile long *)&depth >> 3;
					if ((unsigned long)pixel > *(unsigned short *)z) {
						*(unsigned short *)dst = *(volatile unsigned short *)&color;
					}
					z += xStep * 2;
					dst += xStep * 2;
					depth += dz;
					if (error < 0)
						error += straight;
					else {
						error += diagonal;
						dst += row;
						z += zRow;
					}
				}
			}
		}
		else
		{
			for (; x1 > 0; --x1)
			{
				*(unsigned short *)dst = *(volatile unsigned short *)&color;
				dst += xStep * 2;
				if (error < 0)
					error += straight;
				else {
					error += diagonal;
					dst += row;
				}
			}
		}
	}
	else
	{
		int straight = 2 * x1;
		int error = straight - y1;
		int diagonal = error - y1;
		if (field_5fb4 && field_5fc6)
		{
			unsigned char *z = (unsigned char *)field_5fb4 + y0 * field_5fc0 + x0 * 2;
			long dz = (end.l - start.l) / y1;
			if (field_5fc5)
			{
				for (; y1 > 0; --y1)
				{
					long pixel = *(volatile long *)&depth >> 3;
					if ((unsigned long)pixel > *(unsigned short *)z) {
						*(unsigned short *)z = (unsigned short)pixel;
						*(unsigned short *)dst = *(volatile unsigned short *)&color;
					}
					z += zRow;
					dst += row;
					depth += dz;
					if (error < 0)
						error += straight;
					else {
						error += diagonal;
						dst += xStep * 2;
						z += xStep * 2;
					}
				}
			}
			else
			{
				for (; y1 > 0; --y1)
				{
					long pixel = *(volatile long *)&depth >> 3;
					if ((unsigned long)pixel > *(unsigned short *)z) {
						*(unsigned short *)dst = *(volatile unsigned short *)&color;
					}
					z += zRow;
					dst += row;
					depth += dz;
					if (error < 0)
						error += straight;
					else {
						error += diagonal;
						dst += xStep * 2;
						z += xStep * 2;
					}
				}
			}
		}
		else
		{
			for (; y1 > 0; --y1)
			{
				*(unsigned short *)dst = *(volatile unsigned short *)&color;
				dst += row;
				if (error < 0)
					error += straight;
				else {
					error += diagonal;
					dst += xStep * 2;
				}
			}
		}
	}
	return true;
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c7c5b0, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006b1bd0
tMatrix g_00c7c5b0;

// MATCH-ONLY: the manifest tool reads a global's definition only without a parenthesis.
#define CLUT_PIX_FMT_ID ( (tGLPixFmt::ePixFmtID)2 )

// HYPOTHESIS: the original registers the atexit destructor (0x006b1c10) inside the initializer; VC6
// emits the registration as a function of its own here.
// FUNCTION: STARFLEETOP 0x006b1bf0
tGLPixFmt tClut::fPixFmt = CLUT_PIX_FMT_ID;

// FUNCTION: STARFLEETOP 0x006b1c30
tClut *tClut::mNew( const tGLRgbQuad *param_1 )
{
	tClut *clut = fMasterList;
	while ( clut && memcmp( param_1, clut->field_4004, sizeof( clut->field_4004 ) ) != 0 )
		clut = clut->field_0000;
	if ( clut )
	{
		clut->field_4404++;
		return clut;
	}
	return new tClut( param_1 );
}

// FUNCTION: STARFLEETOP 0x006b1d00
void tClut::mBuildRamps()
{
	union { float f; unsigned long l; } fr, fg, fb;
	for (int i = 0; i < 0x100; i++)
	{
		float r = (float)( pow( field_4004[i].field_0x02 * (1.0 / 255.0), fGamma ) * 255.0 );
		float g = (float)( pow( field_4004[i].field_0x01 * (1.0 / 255.0), fGamma ) * 255.0 );
		float b = (float)( pow( field_4004[i].field_0x00 * (1.0 / 255.0), fGamma ) * 255.0 );
		const float kRStep = r * (1.0f / 32.0f);
		const float kGStep = g * (1.0f / 32.0f);
		const float kBStep = b * (1.0f / 32.0f);
		for (int j = 0x1f; j >= 0; j--)
		{
			fr.f = kFloatToInt + r;
			fg.f = kFloatToInt + g;
			fb.f = kFloatToInt + b;
			// HYPOTHESIS: the original calls fPixFmt( red, green, blue, 0xff ). The operator's body as it is
			// at 0x006b0b00 loads blue first when it is expanded here, so it is written out.
			field_0004[j][i] = (unsigned short)(
				( ( ( fb.l & 0xff ) >> fPixFmt.field_0004[2].field_0004 ) << fPixFmt.field_0004[2].field_0008 ) |
				( ( ( fg.l & 0xff ) >> fPixFmt.field_0004[1].field_0004 ) << fPixFmt.field_0004[1].field_0008 ) |
				( ( ( fr.l & 0xff ) >> fPixFmt.field_0004[0].field_0004 ) << fPixFmt.field_0004[0].field_0008 ) |
				( ( 0xffUL >> fPixFmt.field_0004[3].field_0004 ) << fPixFmt.field_0004[3].field_0008 ) );
			r -= kRStep;
			if (r < 0.0f)
				r = 0.0f;
			g -= kGStep;
			if (g < 0.0f)
				g = 0.0f;
			b -= kBStep;
			if (b < 0.0f)
				b = 0.0f;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006b1ee0
void tClut::mSetPixelFormat( const tGLPixFmt &param_1 )
{
	if ( fPixFmt != param_1 )
	{
		fPixFmt = param_1;
		for ( tClut *clut = fMasterList; clut; clut = clut->field_0000 )
			clut->mBuildRamps();
	}
}
