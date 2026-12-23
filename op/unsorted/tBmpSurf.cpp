// tBmpSurf, a surface over a locked tTexBmp's pixels (name from RTTI).

#include "unsorted/tBmpSurf.h"
#include "dmp3d/common/texBmp.h"

// FUNCTION: STARFLEETOP 0x006a4690
tBmpSurf::tBmpSurf( tTexBmp &bmp )
	: field_64( 0 ), field_68( 0 )
{
	mSetSurfaceDesc( bmp );
}

// FUNCTION: STARFLEETOP 0x006a46f0
// FUNCTION: STARFLEETOP 0x006a4710
tBmpSurf::~tBmpSurf()
{
	if ( field_68 && field_64 )
		field_64->mUnlock();
}

// HYPOTHESIS: ~tGLPixFmt was inline in the original, which destroys pixFmt without a call.
// FUNCTION: STARFLEETOP 0x006a4770
unsigned char tBmpSurf::mSetSurfaceDesc( tTexBmp &bmp )
{
	if ( bmp.mLock() )
	{
		tGLPixFmt pixFmt( (tGLPixFmt::ePixFmtID)0 );
		if ( bmp.field_10c == 8 )
		{
			if ( !bmp.field_140 )
				goto error;
			pixFmt.mSetFormatPAL8();
		}
		else
		{
			unsigned long r, g, b;
			switch ( bmp.field_10c )
			{
			case 24:
			case 32:
				b = 0xff;
				g = 0xff00;
				r = 0xff0000;
				break;
			case 16:
				b = 0x1f;
				g = 0x3e0;
				r = 0x7c00;
				break;
			default:
				goto error;
			}
			pixFmt.mSetFormatRGB( bmp.field_10c,r, g, b, 0 );
		}

		{
			long height = bmp.field_114;
			char *bits = (char *)bmp.field_13c;
			long pitch = bmp.field_120;
			unsigned char bottomUp = bmp.field_124;
			long width = bmp.field_110;
			if ( bottomUp )
			{
				bits += ( height - 1 ) * pitch;
				pitch = -pitch;
			}
			unsigned int count = bmp.field_138;
			const tGLRgbQuad *palette = (const tGLRgbQuad *)bmp.field_140;
			if ( tSysMemSurf::mSetSurfaceDesc( pixFmt, width, height, pitch, bits, palette, count ) )
			{
				if ( field_68 && field_64 )
					field_64->mUnlock();
				field_64 = &bmp;
				field_68 = 1;
				return 1;
			}
		}
error:
		bmp.mUnlock();
	}
	return 0;
}
