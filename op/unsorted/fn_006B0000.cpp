// Unit:      unsorted/fn_006B0000.cpp
// Functions: 0x006b01c0 to 0x006b0b60, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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
