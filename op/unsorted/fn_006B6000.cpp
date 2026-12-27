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

// Writes a run of one pixel, its header tagged 01 in the two top bits, and returns its size in
// bytes. A null destination only measures. The original expands EmitTransparentRun and
// ConvertToNative here. At 32 bits it counts 8 bytes but writes only the header, not the pixel.
// FUNCTION: STARFLEETOP 0x006b6af0
unsigned long EmitRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, unsigned int kRunPix, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent )
{
	if( bIsTransparent )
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

	unsigned int pixel;
	if( kDstBitDepth == 8 )
		pixel = kRunPix;
	else
	{
		if( pSrcPal )
		{
			const tGLRgbQuad& color = pSrcPal[kRunPix];
			pixel = ( ( color.field_0x02 >> targetFmt.field_0004[0].field_0004 ) << targetFmt.field_0004[0].field_0008 ) |
				( ( color.field_0x01 >> targetFmt.field_0004[1].field_0004 ) << targetFmt.field_0004[1].field_0008 ) |
				( ( color.field_0x00 >> targetFmt.field_0004[2].field_0004 ) << targetFmt.field_0004[2].field_0008 ) |
				( ( color.field_0x03 >> targetFmt.field_0004[3].field_0004 ) << targetFmt.field_0004[3].field_0008 );
		}
		else
		{
			tGLRgbQuad color;
			color.field_0x02 = (unsigned char) (kRunPix >> 16);
			color.field_0x01 = (unsigned char) (kRunPix >> 8);
			color.field_0x00 = (unsigned char) kRunPix;
			color.field_0x03 = 0xff;
			pixel = ( ( color.field_0x02 >> targetFmt.field_0004[0].field_0004 ) << targetFmt.field_0004[0].field_0008 ) |
				( ( color.field_0x01 >> targetFmt.field_0004[1].field_0004 ) << targetFmt.field_0004[1].field_0008 ) |
				( ( color.field_0x00 >> targetFmt.field_0004[2].field_0004 ) << targetFmt.field_0004[2].field_0008 ) |
				( ( color.field_0x03 >> targetFmt.field_0004[3].field_0004 ) << targetFmt.field_0004[3].field_0008 );
		}
	}

	switch( kDstBitDepth )
	{
		case 8:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0x40);
				*((unsigned char *) pDestination + kDstOffset + 1) = (unsigned char) pixel;
			}
			return 2;

		case 16:
			if( pDestination )
			{
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset) = (unsigned short) (kRunLen | 0x4000);
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset + 2) = (unsigned short) pixel;
			}
			return 4;

		case 24:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0x40);
				*((unsigned char *) pDestination + kDstOffset + 1) = (unsigned char) pixel;
				*((unsigned char *) pDestination + kDstOffset + 2) = (unsigned char) (pixel >> 8);
				*((unsigned char *) pDestination + kDstOffset + 3) = (unsigned char) (pixel >> 16);
			}
			return 4;

		case 32:
			if( pDestination )
				*(unsigned long *) ((unsigned char *) pDestination + kDstOffset) = kRunLen | 0x40000000;
			return 8;
	}

	return 0;
}

// MATCH-ONLY: the body of ConvertToNative (0x006b6a10) for EmitAntiRun, which the original expands
// in place; the profile does not expand the function itself.
static __forceinline unsigned int ExpandedConvertToNative( const tGLPixFmt& pixFmt, unsigned int pixel, const tGLRgbQuad *pPalette )
{
	if( pPalette )
	{
		const tGLRgbQuad& color = pPalette[pixel];
		return PackColor( &pixFmt, color.field_0x02, color.field_0x01, color.field_0x00, color.field_0x03 );
	}

	tGLRgbQuad color;
	color.field_0x02 = (unsigned char) (pixel >> 16);
	color.field_0x01 = (unsigned char) (pixel >> 8);
	color.field_0x00 = (unsigned char) pixel;
	color.field_0x03 = 0xff;
	return PackColor( &pixFmt, color.field_0x02, color.field_0x01, color.field_0x00, color.field_0x03 );
}

// Writes a run of differing pixels, its header with the two top bits clear, and returns its size
// in bytes. A null destination only measures. The source holds palette indices, or three bytes a
// pixel when there is no palette. The original expands EmitTransparentRun and ConvertToNative here.
// FUNCTION: STARFLEETOP 0x006b6d80
unsigned long EmitAntiRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, const void *pSource, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent )
{
	if( bIsTransparent )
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

	unsigned char *pDst;
	unsigned long size;
	switch( kDstBitDepth )
	{
		case 8:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) kRunLen;
				pDst = (unsigned char *) pDestination + kDstOffset + 1;
			}
			size = kRunLen + 1;
			break;

		case 16:
			if( pDestination )
			{
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset) = (unsigned short) kRunLen;
				pDst = (unsigned char *) pDestination + kDstOffset + 2;
			}
			size = kRunLen * 2 + 2;
			break;

		case 24:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) kRunLen;
				pDst = (unsigned char *) pDestination + kDstOffset + 1;
			}
			size = kRunLen * 3 + 1;
			break;

		case 32:
			if( pDestination )
			{
				*(unsigned long *) ((unsigned char *) pDestination + kDstOffset) = kRunLen;
				pDst = (unsigned char *) pDestination + kDstOffset + 4;
			}
			size = kRunLen * 4 + 4;
			break;

		default:
			return 0;
	}

	if( !pDestination )
		return size;

	for( unsigned int i = 0; i < kRunLen; i++ )
	{
		unsigned int pixel;
		if( kDstBitDepth == 8 )
		{
			pixel = *(const unsigned char *) pSource;
			pSource = (const unsigned char *) pSource + 1;
		}
		else
		{
			if( pSrcPal )
			{
				pixel = *(const unsigned char *) pSource;
				pSource = (const unsigned char *) pSource + 1;
			}
			else
			{
				const unsigned char *pSrc = (const unsigned char *) pSource;
				pixel = ( ( ( pSrc[2] << 8 ) | pSrc[1] ) << 8 ) | pSrc[0];
				pSource = pSrc + 3;
			}
			pixel = ExpandedConvertToNative( targetFmt, pixel, pSrcPal );
		}

		switch( kDstBitDepth )
		{
			case 8:
				*pDst = (unsigned char) pixel;
				pDst += 1;
				break;

			case 16:
				*(unsigned short *) pDst = (unsigned short) pixel;
				pDst += 2;
				break;

			case 24:
				pDst[0] = (unsigned char) pixel;
				pDst[1] = (unsigned char) (pixel >> 8);
				pDst[2] = (unsigned char) (pixel >> 16);
				pDst += 3;
				break;

			case 32:
				*(unsigned long *) pDst = pixel;
				pDst += 4;
				break;
		}
	}

	return size;
}
