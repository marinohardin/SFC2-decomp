// Unit:      unsorted/fn_006B0000.cpp
// Functions: 0x006b01c0 to 0x006b0b60, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tClut.h"

// HYPOTHESIS: the triangle rasterizer's state, as in unsorted/fn_006AE000.cpp.
extern char g_00c7c56c;    // add the texels to the pixels instead of replacing them
extern long g_00c7c410;    // the steps per pixel: u
extern long g_00c7c414;    // v
extern long g_00c7c4fc;    // shift from v to a texture row
extern long g_00c7c568;    // mask of the column
extern long g_00c7c420;    // mask of the row
extern unsigned char *g_00c7c50c;    // the texels, 8 bits each
extern unsigned char g_00c7c560;    // the transparent texel
extern unsigned short *g_00c7c4a4;    // the colour table, a row of 256 for each shade
extern unsigned long g_00c7c54c;    // the bits a sum's channels overflow into
extern long g_00c7c3c8;    // the steps per pixel: red, or the shade
extern long g_00c7c558;    // green
extern long g_00c7c550;    // blue

// The last argument is the shade's offset in the colour table.
// FUNCTION: STARFLEETOP 0x006b01c0
void Flat_Tex_ColorKey( int count, unsigned short *pixels, long u, long v, long shade )
{
	if (g_00c7c56c)
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
			if (index != g_00c7c560)
			{
				unsigned long pixel = *dst;
				unsigned long texel = g_00c7c4a4[(index + shade) & 0x1fff];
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
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
	else
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
			if (index != g_00c7c560)
				*dst = g_00c7c4a4[(index + shade) & 0x1fff];
			dst++;
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
}

// The original's 0x006aedb0, expanded in place twice in Gouraud.
// HYPOTHESIS: ids 2 and 3 are the 555 and 565 formats (the shifts below).
inline unsigned int NativeColor( unsigned long r, unsigned long g, unsigned long b )
{
	if (tClut::fPixFmt.field_0034 == 2)
		return ((((r & ~7) << 5) | (g & ~7)) << 2) | (b >> 3);
	if (tClut::fPixFmt.field_0034 == 3)
		return ((((r & ~7) << 5) | (g & ~3)) << 3) | (b >> 3);
	return PackColor( &tClut::fPixFmt, r, g, b, 0xff );    // MATCH-ONLY: fPixFmt( r, g, b, 0xff )
}

// FUNCTION: STARFLEETOP 0x006b0320
void Gouraud( int count, unsigned short *pixels, long r, long g, long b )
{
	if (g_00c7c56c)
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned long pixel = *dst;
			unsigned long red = r >> 19;
			unsigned long green = g >> 19;
			unsigned long blue = b >> 19;
			unsigned long color = NativeColor( red, green, blue );
			unsigned long sum = color + pixel;
			unsigned long overflow = (sum ^ color ^ pixel) & g_00c7c54c;
			if (overflow)
			{
				sum -= overflow;
				overflow -= overflow >> 5;
				sum |= overflow;
			}
			*dst = (unsigned short)sum;
			dst++;
			r += g_00c7c3c8;
			g += g_00c7c558;
			b += g_00c7c550;
		}
	}
	else
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned long red = r >> 19;
			unsigned long green = g >> 19;
			unsigned long blue = b >> 19;
			*dst = (unsigned short)NativeColor( red, green, blue );
			dst++;
			r += g_00c7c3c8;
			g += g_00c7c558;
			b += g_00c7c550;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006b0570
void Flat( int count, unsigned short *pixels, unsigned long color )
{
	if (g_00c7c56c)
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned long pixel = *dst;
			unsigned long sum = color + pixel;
			unsigned long overflow = (sum ^ color ^ pixel) & g_00c7c54c;
			if (overflow)
			{
				sum -= overflow;
				overflow -= overflow >> 5;
				sum |= overflow;
			}
			*dst = (unsigned short)sum;
			dst++;
		}
	}
	else
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			*dst = (unsigned short)color;
			dst++;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006b0b00
unsigned long tGLPixFmt::operator()( unsigned long r, unsigned long g, unsigned long b, unsigned long a ) const
{
	unsigned long pixel = ( ( b & 0xff ) >> field_0004[2].field_0004 ) << field_0004[2].field_0008;
	pixel |= ( ( g & 0xff ) >> field_0004[1].field_0004 ) << field_0004[1].field_0008;
	pixel |= ( ( r & 0xff ) >> field_0004[0].field_0004 ) << field_0004[0].field_0008;
	pixel |= ( ( a & 0xff ) >> field_0004[3].field_0004 ) << field_0004[3].field_0008;
	return pixel;
}
