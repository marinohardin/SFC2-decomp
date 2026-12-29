// Unit:      unsorted/fn_006B6000.cpp
// Functions: 0x006b6080 to 0x006b6d80, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"

unsigned long EmitTransparentRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, unsigned int kRunLen );    // 0x006b6960
unsigned int ConvertToNative( const tGLPixFmt& pixFmt, unsigned int pixel, const tGLRgbQuad *pPalette );    // 0x006b6a10
unsigned long EmitRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, unsigned int kRunPix, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent );    // 0x006b6af0
unsigned long EmitAntiRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, const void *pSource, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent );    // 0x006b6d80

// MATCH-ONLY: the bodies of tGLRectI::mWidth (0x006a2220) and mHeight (0x006a2240), which the
// original expands here.
static __forceinline int RectWidth( const tGLRectI& rect )
{
	int width = rect.right - rect.left;
	return width < 0 ? 0 : width;
}

static __forceinline int RectHeight( const tGLRectI& rect )
{
	int height = rect.bottom - rect.top;
	return height < 0 ? 0 : height;
}

// HYPOTHESIS: reads one source pixel: a palette index, the low 15 bits of a 16-bit pixel moved up
// by three, or the three colour bytes. The original expands this wherever it is needed.
static __forceinline unsigned int ReadSourcePixel( const unsigned char *pSource, int kSrcBitDepth )
{
	switch( kSrcBitDepth )
	{
		case 8:
			return *pSource;

		case 16:
			return ( *(const unsigned short *) pSource & 0x7fff ) << 3;

		case 24:
		case 32:
			return ( ( ( pSource[2] << 8 ) | pSource[1] ) << 8 ) | pSource[0];
	}

	return 0;
}

// MATCH-ONLY: the body of ConvertToNative (0x006b6a10) with the call of the packing operator kept,
// as the original expands it in _RunLenCompressSprite.
static __forceinline unsigned int ConvertWithOperator( const tGLPixFmt& pixFmt, unsigned int pixel, const tGLRgbQuad *pPalette )
{
	if( pPalette )
		return pixFmt( pPalette[pixel] );

	tGLRgbQuad color;
	color.field_0x02 = (unsigned char) (pixel >> 16);
	color.field_0x01 = (unsigned char) (pixel >> 8);
	color.field_0x00 = (unsigned char) pixel;
	color.field_0x03 = 0xff;
	return pixFmt( color );
}

// MATCH-ONLY: EmitRun (0x006b6af0) as the original expands it the first time.
static __forceinline unsigned long ExpandedEmitRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, unsigned int kRunPix, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent )
{
	if( bIsTransparent )
		return EmitTransparentRun( pDestination, kDstOffset, kDstBitDepth, kRunLen );

	unsigned int pixel;
	if( kDstBitDepth == 8 )
		pixel = kRunPix;
	else
		pixel = ConvertWithOperator( targetFmt, kRunPix, pSrcPal );

	switch( kDstBitDepth )
	{
		case 8:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset + 1) = (unsigned char) pixel;
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0x40);
			}
			return 2;

		case 16:
			if( pDestination )
			{
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset + 2) = (unsigned short) pixel;
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset) = (unsigned short) (kRunLen | 0x4000);
			}
			return 4;

		case 24:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset + 1) = (unsigned char) pixel;
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0x40);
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

// MATCH-ONLY: EmitRun (0x006b6af0) as the original expands it the second time, where it calls
// ConvertToNative. The size is in a local so that the compiler keeps ebp free in the first one.
static __forceinline unsigned long ExpandedEmitRunWithCall( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, unsigned int kRunPix, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent )
{
	if( bIsTransparent )
		return EmitTransparentRun( pDestination, kDstOffset, kDstBitDepth, kRunLen );

	unsigned int pixel;
	if( kDstBitDepth == 8 )
		pixel = kRunPix;
	else
		pixel = ConvertToNative( targetFmt, kRunPix, pSrcPal );

	unsigned long size = 0;
	switch( kDstBitDepth )
	{
		case 8:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset + 1) = (unsigned char) pixel;
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0x40);
			}
			size = 2;
			break;

		case 16:
			if( pDestination )
			{
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset + 2) = (unsigned short) pixel;
				*(unsigned short *) ((unsigned char *) pDestination + kDstOffset) = (unsigned short) (kRunLen | 0x4000);
			}
			size = 4;
			break;

		case 24:
			if( pDestination )
			{
				*((unsigned char *) pDestination + kDstOffset + 1) = (unsigned char) pixel;
				*((unsigned char *) pDestination + kDstOffset) = (unsigned char) (kRunLen | 0x40);
				*((unsigned char *) pDestination + kDstOffset + 2) = (unsigned char) (pixel >> 8);
				*((unsigned char *) pDestination + kDstOffset + 3) = (unsigned char) (pixel >> 16);
			}
			size = 4;
			break;

		case 32:
			if( pDestination )
				*(unsigned long *) ((unsigned char *) pDestination + kDstOffset) = kRunLen | 0x40000000;
			size = 8;
			break;
	}

	return size;
}

// MATCH-ONLY: EmitAntiRun (0x006b6d80) as the original expands it in _RunLenCompressSprite, with
// the calls of EmitTransparentRun and ConvertToNative kept.
static __forceinline unsigned long ExpandedEmitAntiRun( void *pDestination, unsigned long kDstOffset, int kDstBitDepth, const tGLPixFmt& targetFmt, unsigned int kRunLen, const void *pSource, const tGLRgbQuad *pSrcPal, unsigned char bIsTransparent )
{
	if( bIsTransparent )
		return EmitTransparentRun( pDestination, kDstOffset, kDstBitDepth, kRunLen );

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
			pixel = ConvertToNative( targetFmt, pixel, pSrcPal );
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

// Writes a surface as runs and returns the size in bytes; a null destination only measures. The
// data starts with one offset per row, then each row is a series of runs of one pixel, runs of
// differing pixels and, when bUseTransparency is set, runs of the transparent pixel.
// HYPOTHESIS: not exact. The stack slots of kMaxRunLen, pRunStart, kPix, kRunPix and kSrcPixelSize
// are in another order, and the second expansion of EmitRun holds its size in ebp, where the
// original holds the bit depth there.
// FUNCTION: STARFLEETOP 0x006b6080
unsigned long _RunLenCompressSprite( void *pDestination, const tGLPixFmt& targetFmt, tGLSurface *pSurface, unsigned char bUseTransparency, unsigned int kTransparentPix )
{
	int kDstBitDepth = targetFmt.field_0038;
	const unsigned char *pBits = (const unsigned char *) pSurface->mGetBitsPtr();
	long kPitch = pSurface->mGetPitch();
	int kSrcBitDepth = pSurface->mGetPixFmt().field_0038;
	int kWidth = RectWidth( pSurface->mGetBounds() );
	int kHeight = RectHeight( pSurface->mGetBounds() );
	const tGLRgbQuad *pSrcPal = pSurface->mGetPalette();

	if( kDstBitDepth == 8 && kSrcBitDepth != 8 )
		return 0;

	switch( kSrcBitDepth )
	{
		case 8:
			if( kDstBitDepth == 8 )
				pSrcPal = 0;
			else if( !pSrcPal )
				return 0;
			break;

		case 16:
		case 24:
		case 32:
			pSrcPal = 0;
			break;

		default:
			return 0;
	}

	unsigned long kOffset = kHeight * sizeof( unsigned long );
	unsigned int kMaxRunLen;
	switch( kDstBitDepth )
	{
		case 8:
		case 24:
			kMaxRunLen = 0x3f;
			break;

		case 16:
			kMaxRunLen = 0x3fff;
			break;

		case 32:
			kMaxRunLen = 0x3fffffff;
			break;
	}

	const unsigned char *pSource = pBits;
	int kSrcPixelSize = kSrcBitDepth / 8;
	for( int y = 0; y < kHeight; y++ )
	{
		const unsigned char *pRunStart = pSource;
		const unsigned char *pNextRow = pSource + kPitch;
		unsigned int kRunPix = ReadSourcePixel( pSource, kSrcBitDepth );
		unsigned char bRunTransparent = bUseTransparency && kRunPix == kTransparentPix;
		unsigned int kRunLen = 0;
		unsigned char bIsRun = 1;

		if( pDestination )
			((unsigned long *) pDestination)[y] = kOffset;

		for( int x = 0; x < kWidth; x++ )
		{
			unsigned int kPix = ReadSourcePixel( pSource, kSrcBitDepth );
			unsigned char bPixTransparent = bUseTransparency && kPix == kTransparentPix;

			if( kPix == kRunPix )
			{
				if( bIsRun )
				{
					if( kRunLen >= kMaxRunLen )
					{
						kOffset += ExpandedEmitRun( pDestination, kOffset, kDstBitDepth, targetFmt, kRunLen, kRunPix, pSrcPal, bRunTransparent );
						kRunLen = 0;
					}
				}
				else
				{
					// The run of differing pixels ends at the end of the row, at the longest run, where
					// the transparency changes, or where the next pixel is the same too.
					unsigned char bEndRun = 1;
					if( x + 1 < kWidth && kRunLen < kMaxRunLen && bRunTransparent == bPixTransparent )
						bEndRun = ReadSourcePixel( pSource + kSrcPixelSize, kSrcBitDepth ) == kRunPix;

					if( bEndRun )
					{
						kRunLen--;
						if( kRunLen )
							kOffset += ExpandedEmitAntiRun( pDestination, kOffset, kDstBitDepth, targetFmt, kRunLen, pRunStart, pSrcPal, bRunTransparent );
						bRunTransparent = bPixTransparent;
						kRunLen = 1;
						bIsRun = 1;
					}
				}
			}
			else
			{
				if( !bIsRun )
				{
					if( kRunLen == kMaxRunLen || bRunTransparent != bPixTransparent )
					{
						kOffset += EmitAntiRun( pDestination, kOffset, kDstBitDepth, targetFmt, kRunLen, pRunStart, pSrcPal, bRunTransparent );
						kRunLen = 0;
						pRunStart = pSource;
						bRunTransparent = bPixTransparent;
					}
				}
				else
				{
					if( kRunLen < 3 && bRunTransparent == bPixTransparent )
						pRunStart = pSource - kRunLen * kSrcPixelSize;
					else
					{
						pRunStart = pSource;
						kOffset += ExpandedEmitRunWithCall( pDestination, kOffset, kDstBitDepth, targetFmt, kRunLen, kRunPix, pSrcPal, bRunTransparent );
						kRunLen = 0;
						bRunTransparent = bPixTransparent;
					}
					bIsRun = 0;
				}
			}

			kRunLen++;
			pSource += kSrcPixelSize;
			kRunPix = kPix;
		}

		if( bIsRun )
			kOffset += EmitRun( pDestination, kOffset, kDstBitDepth, targetFmt, kRunLen, kRunPix, pSrcPal, bRunTransparent );
		else
			kOffset += EmitAntiRun( pDestination, kOffset, kDstBitDepth, targetFmt, kRunLen, pRunStart, pSrcPal, bRunTransparent );

		pSource = pNextRow;
	}

	return kOffset;
}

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
