// Unit:      unsorted/fn_006AF000.cpp
// Functions: 0x006af060 to 0x006afff0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006AF000.h"

// HYPOTHESIS: the triangle rasterizer's state, as in unsorted/fn_006AE000.cpp.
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
extern unsigned char g_00c7c560;    // the transparent texel
extern unsigned long g_00c7c54c;   // the bits a sum's channels overflow into

// FUNCTION: STARFLEETOP 0x006af060
void Gouraud_Tex_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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

// FUNCTION: STARFLEETOP 0x006af240
void Gouraud_Tex( int count, unsigned short *pixels, long u, long v, long shade )
{
	if (g_00c7c56c)
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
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
			dst++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
	else
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
			unsigned long row = (shade >> 19) & 0xff;
			*dst = g_00c7c4a4[(index + (row << 8)) & 0x1fff];
			dst++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006af3d0
void Flat_Tex_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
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
				*dst = g_00c7c4a4[(index + shade) & 0x1fff];
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006af580
void Flat_Tex_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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
				unsigned long pixel = *dst;
				unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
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
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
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
				unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				*dst = g_00c7c4a4[(index + shade) & 0x1fff];
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006af720
void Flat_Tex( int count, unsigned short *pixels, long u, long v, long shade )
{
	if (g_00c7c56c)
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned long pixel = *dst;
			unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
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
			unsigned long index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
			*dst = g_00c7c4a4[(index + shade) & 0x1fff];
			dst++;
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006af870
void Gouraud_Tex_ColorKey_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
				{
					*zbuf = (unsigned short)depth;
					unsigned long pixel = *dst;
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
				{
					*zbuf = (unsigned short)depth;
					unsigned long row = (shade >> 19) & 0xff;
					*dst = g_00c7c4a4[(index + (row << 8)) & 0x1fff];
				}
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006afa80
void Gouraud_Tex_ColorKey_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
				{
					unsigned long pixel = *dst;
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
				{
					unsigned long row = (shade >> 19) & 0xff;
					*dst = g_00c7c4a4[(index + (row << 8)) & 0x1fff];
				}
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006afc80
void Gouraud_Tex_ColorKey( int count, unsigned short *pixels, long u, long v, long shade )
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
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
	else
	{
		unsigned short *dst = pixels;
		while (count-- > 0)
		{
			unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
			if (index != g_00c7c560)
			{
				unsigned long row = (shade >> 19) & 0xff;
				*dst = g_00c7c4a4[(index + (row << 8)) & 0x1fff];
			}
			dst++;
			u += g_00c7c410;
			v += g_00c7c414;
			shade += g_00c7c3c8;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006afe20
void Flat_Tex_ColorKey_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
				{
					*zbuf = (unsigned short)depth;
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
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
				{
					*zbuf = (unsigned short)depth;
					*dst = g_00c7c4a4[(index + shade) & 0x1fff];
				}
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006afff0
void Flat_Tex_ColorKey_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade )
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
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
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
				unsigned char index = g_00c7c50c[((u >> 19) & g_00c7c568) | ((v >> g_00c7c4fc) & g_00c7c420)];
				if (index != g_00c7c560)
					*dst = g_00c7c4a4[(index + shade) & 0x1fff];
			}
			dst++;
			zbuf++;
			u += g_00c7c410;
			v += g_00c7c414;
		}
	}
}
