// Unit:      unsorted/fn_006B6000.cpp
// Functions: 0x006b6080 to 0x006b6d80, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGLPixFmt.h"

// Writes the header of a transparent run, tagged in its two top bits, and returns its size in
// bytes. A null destination only measures.
// FUNCTION: STARFLEETOP 0x006b6960
unsigned long EmitTransparentRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, unsigned int kRunLen )
{
	switch( kDstBitDepth )
	{
		case 8:
		case 24:
			if( pDestination )
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0xc0);
			return 1;

		case 16:
			if( pDestination )
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset) = (unsigned short) (kRunLen | 0xc000);
			return 2;

		case 32:
			if( pDestination )
				*(unsigned long *) ((unsigned char *) pDestination + kDstOffset) = kRunLen | 0xc0000000;
			return 4;
	}

	return 0;
}

// Packs a pixel for the given format: an index into the palette, or, with no palette, a colour
// 0x00rrggbb that gets an opaque fourth byte. The packing is tGLPixFmt::operator() (0x004b65af),
// which the original expands here twice.
// FUNCTION: STARFLEETOP 0x006b6a10
unsigned int ConvertToNative( const tGLPixFmt& pixFmt, unsigned int pixel, const tGLRgbQuad *pPalette )
{
	if( pPalette )
	{
		const tGLRgbQuad& color = pPalette[pixel];
		return ( ( color.field_0x02 >> pixFmt.field_0004[0].field_0004 ) << pixFmt.field_0004[0].field_0008 ) |
			( ( color.field_0x01 >> pixFmt.field_0004[1].field_0004 ) << pixFmt.field_0004[1].field_0008 ) |
			( ( color.field_0x00 >> pixFmt.field_0004[2].field_0004 ) << pixFmt.field_0004[2].field_0008 ) |
			( ( color.field_0x03 >> pixFmt.field_0004[3].field_0004 ) << pixFmt.field_0004[3].field_0008 );
	}

	tGLRgbQuad color;
	color.field_0x02 = (unsigned char) (pixel >> 16);
	color.field_0x01 = (unsigned char) (pixel >> 8);
	color.field_0x00 = (unsigned char) pixel;
	color.field_0x03 = 0xff;
	return ( ( color.field_0x02 >> pixFmt.field_0004[0].field_0004 ) << pixFmt.field_0004[0].field_0008 ) |
		( ( color.field_0x01 >> pixFmt.field_0004[1].field_0004 ) << pixFmt.field_0004[1].field_0008 ) |
		( ( color.field_0x00 >> pixFmt.field_0004[2].field_0004 ) << pixFmt.field_0004[2].field_0008 ) |
		( ( color.field_0x03 >> pixFmt.field_0004[3].field_0004 ) << pixFmt.field_0004[3].field_0008 );
}
