// Unit:      unsorted/fn_006AE000.cpp
// Functions: 0x006aedb0 to 0x006aee70, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tClut.h"

// The colour in the pixel format of tClut; 0x006b0320 has the same body expanded in place
// (the inline copy in unsorted/fn_006B0000.cpp).
// HYPOTHESIS: ids 2 and 3 are the 555 and 565 formats (the shifts below).
// FUNCTION: STARFLEETOP 0x006aedb0
unsigned int NativeColor( unsigned long r, unsigned long g, unsigned long b )
{
	if (tClut::fPixFmt.field_0034 == 2)
		return ((((r & ~7) << 5) | (g & ~7)) << 2) | (b >> 3);
	if (tClut::fPixFmt.field_0034 == 3)
		return ((((r & ~7) << 5) | (g & ~3)) << 3) | (b >> 3);
	return PackColor( &tClut::fPixFmt, r, g, b, 0xff );    // MATCH-ONLY: fPixFmt( r, g, b, 0xff )
}

// HYPOTHESIS: the triangle rasterizer's state, read by the span functions from 0x006aee70 on.
extern char g_00c7c56c;    // add the texels to the pixels instead of replacing them
extern long g_00c7c418;    // the steps per pixel: depth
extern long g_00c7c410;    // u
extern long g_00c7c414;    // v
extern long g_00c7c3c8;    // shade
extern long g_00c7c4fc;    // shift from v to a texture row
extern long g_00c7c568;    // mask of the column
extern long g_00c7c420;    // mask of the row
extern unsigned char *g_00c7c50c;    // the texels, 8 bits each
extern unsigned short *g_00c7c4a4;    // the colour table, a row of 256 for each shade
extern unsigned long g_00c7c54c;    // the bits a sum's channels overflow into

// FUNCTION: STARFLEETOP 0x006aee70
void Gouraud_Tex_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
{
	if (g_00c7c56c)
	{
		unsigned short *dst = pixels;
		unsigned short *zbuf = depths;
		while (count-- > 0)
		{
			unsigned long depth = z >> 3;
			z += g_00c7c418;
			if (depth > *zbuf)
			{
				*zbuf = (unsigned short)depth;
				unsigned long pixel = *dst;
				unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				unsigned long row = (shade >> 19) & 0xff;
				unsigned long texel = g_00c7c4a4[(index + (row << 8)) & 0x1fff];
				unsigned long sum = texel + pixel;
				unsigned long overflow = (sum ^ texel ^ pixel) & g_00c7c54c;
				if (overflow)
				{
					sum -= overflow;
					overflow -= overflow >> 5;
					sum |= overflow;
				}
				*dst = (unsigned short)sum;
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
	else
	{
		unsigned short *dst = pixels;
		unsigned short *zbuf = depths;
		while (count-- > 0)
		{
			unsigned long depth = z >> 3;
			z += g_00c7c418;
			if (depth > *zbuf)
			{
				*zbuf = (unsigned short)depth;
				unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				unsigned long row = (shade >> 19) & 0xff;
				*dst = g_00c7c4a4[(index + (row << 8)) & 0x1fff];
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
}
