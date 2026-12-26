// Unit:      unsorted/fn_006B1000.cpp
// Functions: 0x006b1050 to 0x006b1ee0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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
bool tSWView3D::vfunction98(int a, int b, int c, unsigned char d)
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
