// Unit:      unsorted/fn_006A8E50.cpp
// Functions: 0x006a8e50 to 0x006a8e50, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tDDTexFmt.h"
#include "unsorted/tSysMemSurf.h"

// MATCH-ONLY: the original inlined tGLRectI::mWidth and mHeight (0x006a2220, 0x006a2240) here;
// they are defined out of line for their own addresses.
static inline int RectWidth( const tGLRectI &rect )
{
	int width = rect.right - rect.left;
	return width < 0 ? 0 : width;
}

static inline int RectHeight( const tGLRectI &rect )
{
	int height = rect.bottom - rect.top;
	return height < 0 ? 0 : height;
}

// HYPOTHESIS: an inline function, expanded three times in mLoadTexture: the format that keeps the
// most bits of red, green and blue, of those with the given depth (0: any) and, if asked, alpha.
static inline tDDTexFmt *FindBestFormat( tDDTexFmt *first, unsigned long bpp, bool alpha )
{
	tDDTexFmt *best = 0;
	for ( tDDTexFmt *fmt = first; fmt; fmt = fmt->field_5c )
	{
		if ( bpp && fmt->field_0038 != bpp )
			continue;
		if ( alpha && !fmt->field_0004[3].field_0000 )
			continue;
		if ( !best )
			best = fmt;
		else if ( fmt->field_0004[0].field_0004 < best->field_0004[0].field_0004 &&
			fmt->field_0004[1].field_0004 < best->field_0004[1].field_0004 &&
			fmt->field_0004[2].field_0004 < best->field_0004[2].field_0004 )
			best = fmt;
	}
	return best;
}

// Creates the texture in the closest format the device lists and copies the surface into it,
// bottom row first. With a colour key, the pixels of that colour lose their alpha: in the palette
// when the texture has one, else pixel by pixel.
// The list's nodes are taken as tDDTexFmt, as in unsorted/fn_006A8000.cpp.
// Not exact (64%). The blocks and calls agree; the registers do not. The original keeps this and
// then the new texture in esi, formats and then height in ebx, the bottom row in ebp, and reloads
// surf after mLock; VC6 here swaps esi and ebx, puts the row in edi, and moves srcBits - 8 out of
// the pixel loop into a frame slot of its own (0x498 bytes for 0x494).
// What moves it: with "if ( !best || ... )" as one test in FindBestFormat, this and formats are
// right up to mCreateTexture, but surf then keeps ebp and texture is spilled (46%). With
// "match = *src == key" the frame is 0x494, but the tests become sete. No change from the order of
// the rows, counting down, a separate negated pitch, inline functions for the pixel loop, or the
// body inside the switch.
// HYPOTHESIS: the two inline parts and the statement forms; the register allocation differs.
// FUNCTION: STARFLEETOP 0x006a8e50
unsigned char tD3DViewMgr::mLoadTexture( int index, tGLSurface &surf, unsigned char keyed, unsigned long key )
{
	if ( (unsigned int)( index - 1 ) >= 0x1000 )
		return false;

	const tGLPixFmt &srcFmt = surf.mGetPixFmt();
	unsigned long bpp = srcFmt.field_0038;
	tDDTexFmt *fmt;
	for ( fmt = (tDDTexFmt *)formats; fmt; fmt = fmt->field_5c )
	{
		if ( fmt->field_0038 != bpp )
			continue;
		if ( srcFmt.field_0034 == 1 && fmt->field_0034 == 1 )
		{
			if ( !keyed || ( flags & 0x80 ) )
				break;
		}
		else if ( srcFmt.field_0034 != 1 )
		{
			if ( !keyed || ( fmt->field_0004[3].field_0000 && fmt->field_0004[0].field_0004 < srcFmt.field_0004[0].field_0004 ) )
				break;
		}
	}

	if ( !fmt )
	{
		if ( keyed )
		{
			fmt = FindBestFormat( (tDDTexFmt *)formats, 16, true );
			if ( !fmt )
			{
				fmt = FindBestFormat( (tDDTexFmt *)formats, 0, true );
				if ( !fmt )
					return false;
			}
		}
		else
		{
			fmt = FindBestFormat( (tDDTexFmt *)formats, 16, false );
			if ( !fmt )
				return false;
		}
	}

	switch ( fmt->field_0038 )
	{
	case 8:
	case 16:
	case 24:
	case 32:
		break;
	default:
		return false;
	}

	tGLRgbQuad keyedPalette[256];
	const tGLRgbQuad *palette;
	bool paletteKeyed;
	if ( keyed && fmt->field_0034 == 1 )
	{
		paletteKeyed = true;
		palette = surf.mGetPalette();
		for ( unsigned int i = 0; i < 256; i++ )
		{
			keyedPalette[i] = palette[i];
			if ( i == key )
				keyedPalette[i].field_0x03 = 0;
		}
		palette = keyedPalette;
	}
	else
	{
		paletteKeyed = false;
		palette = surf.mGetPalette();
	}

	tGLSurface *texture = mCreateTexture( index, *fmt, RectWidth( surf.mGetBounds() ), RectHeight( surf.mGetBounds() ), palette );
	if ( !texture )
		return false;

	if ( surf.mLock() )
	{
		int width = RectWidth( surf.mGetBounds() );
		int height = RectHeight( surf.mGetBounds() );
		long pitch = surf.mGetPitch();
		unsigned char *bits = (unsigned char *)surf.mGetBitsPtr() + ( height - 1 ) * pitch;
		pitch = -pitch;

		tSysMemSurf flipped;
		if ( flipped.mSetSurfaceDesc( surf.mGetPixFmt(), width, height, pitch, bits, surf.mGetPalette(), 256 ) )
		{
			texture->mCopyBits( texture->mGetBounds(), &flipped, 0, 0 );

			if ( !paletteKeyed && keyed && texture->mLock() )
			{
				unsigned long srcBits = flipped.field_18.field_0038;
				unsigned long destBits = texture->mGetPixFmt().field_0038;
				unsigned long srcBytes = srcBits / 8;
				unsigned long destBytes = destBits / 8;
				unsigned long mask = ~texture->mGetPixFmt().field_0004[3].field_0000;
				unsigned char *srcRow = bits;
				unsigned char *destRow = (unsigned char *)texture->mGetBitsPtr();
				long destPitch = texture->mGetPitch();

				for ( int y = 0; y < height; y++ )
				{
					unsigned char *dest = destRow;
					unsigned char *src = srcRow;
					for ( int x = 0; x < width; x++ )
					{
						bool match;
						switch ( srcBits )
						{
						case 8:
							if ( *src == key )
								match = true;
							else
								match = false;
							break;
						case 16:
							if ( *(unsigned short *)src == key )
								match = true;
							else
								match = false;
							break;
						case 24:
							if ( src[0] == ( key & 0xff ) && src[1] == ( ( key >> 8 ) & 0xff ) && src[2] == ( ( key >> 16 ) & 0xff ) )
								match = true;
							else
								match = false;
							break;
						case 32:
							if ( *(unsigned long *)src == key )
								match = true;
							else
								match = false;
							break;
						default:
							match = false;
							break;
						}

						if ( match )
						{
							switch ( destBits )
							{
							case 8:
								*dest &= mask;
								break;
							case 16:
								*(unsigned short *)dest &= mask;
								break;
							case 32:
								*(unsigned long *)dest &= mask;
								break;
							}
						}
						src += srcBytes;
						dest += destBytes;
					}
					destRow += destPitch;
					srcRow += pitch;
				}
				texture->mUnlock();
			}
		}
		surf.mUnlock();
	}
	return true;
}
