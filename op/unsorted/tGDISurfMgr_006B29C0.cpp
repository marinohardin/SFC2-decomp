//	tGDISurfMgr_006B29C0.cpp: tGDISurfMgr members of the 0x006b2000 and 0x006b3000 pages.
// Evidence:  page (original file unknown)

#include "unsorted/tGDISurfMgr.h"
#include "unsorted/tGDISurface.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLSurfMgr.h"
#include "unsorted/tOSDisplayMgr.h"

extern tOSDisplayMgr &gOSDisplayMgr;    // 0x00c7c680

// FUNCTION: STARFLEETOP 0x006b2ad0
unsigned char tGDISurfMgr::mInitWindowed( unsigned int kBitDepth, unsigned int kBackWidth, unsigned int kBackHeight, void *pWnd, void * )
{
	mDone();

	if ( !IsWindow( (HWND)pWnd ) )
	{
		field_0004 = 12;
	}
	else if ( mInitBackBuffer( kBitDepth, kBackWidth, kBackHeight ) )
	{
		field_0010 = (HWND)pWnd;
		field_0004 = 0;
		return 1;
	}

	return 0;
}

// MATCH-ONLY: defined here, not in address order: as the first function of the file VC6 writes its
// epilogue out twice. The original's file has mEnumDispModes (0x006b2860) and mInitFullScreenBitBlt
// (0x006b2890) before it; once one of them is written here, this moves back above mInitWindowed.
// FUNCTION: STARFLEETOP 0x006b29c0
unsigned char tGDISurfMgr::mInitBackBuffer( unsigned int kBitDepth, unsigned int kBackWidth, unsigned int kBackHeight )
{
	unsigned long blueMask, greenMask, redMask;

	switch ( kBitDepth )
	{
	case 8:
		blueMask = 0;
		greenMask = 0;
		redMask = 0;
		break;
	case 16:
		blueMask = 0x1f;
		greenMask = 0x3e0;
		redMask = 0x7c00;
		break;
	case 24:
	case 32:
		blueMask = 0xff;
		greenMask = 0xff00;
		redMask = 0xff0000;
		break;
	default:
		field_0004 = 10;
		return 0;
	}

	tGLPixFmt pixFmt( (tGLPixFmt::ePixFmtID)0 );
	pixFmt.mSetFormatRGB( kBitDepth, redMask, greenMask, blueMask, 0 );
	field_000c = mCreateSurface( pixFmt, kBackWidth, kBackHeight, 1 );
	if ( !field_000c )
	{
		mDone();
		return 0;
	}
	return 1;
}

// Inline: mTrueRelease (0x006b3200) holds the destructor with this body expanded in it.
// FUNCTION: STARFLEETOP 0x006b2b30
inline void tGDISurfMgr::mDone()
{
	// HYPOTHESIS: the base call; tGDISurfMgr.h does not declare the base yet, hence the cast.
	( (tGLSurfMgr *)this )->tGLSurfMgr::mDone();

	if ( fMemDC )
	{
		DeleteDC( fMemDC );
		fMemDC = 0;
	}

	field_0010 = 0;

	if ( field_000c )
	{
		field_000c->mRelease();
		field_000c = 0;
	}

	gOSDisplayMgr.mDone();
}

// MATCH-ONLY: the original inlined tGLRectI::mWidth and mHeight (0x006a2220, 0x006a2240) in the
// two functions below; tGLRectI.h only declares them, so their bodies are repeated here.
static __forceinline int RectWidth( const tGLRectI &rect )
{
	int width = rect.right - rect.left;
	return width < 0 ? 0 : width;
}

static __forceinline int RectHeight( const tGLRectI &rect )
{
	int height = rect.bottom - rect.top;
	return height < 0 ? 0 : height;
}

// FUNCTION: STARFLEETOP 0x006b2b80
unsigned char tGDISurfMgr::mSwapBuffers( unsigned char )
{
	tGLSurface *surface = field_000c;
	if ( !surface )
	{
		field_0004 = 3;
		return 0;
	}

	if ( surface->mGetLockCnt() > 0 )
		return 0;

	HBITMAP hBitmap = (HBITMAP)surface->mGetOSSpecificPtr();
	if ( !hBitmap )
	{
		field_0004 = 13;
		return 0;
	}

	HGDIOBJ hOldBitmap = SelectObject( fMemDC, hBitmap );

	int width = RectWidth( surface->mGetBounds() );
	int height = RectHeight( surface->mGetBounds() );

	HDC hDC = GetDC( field_0010 );
	unsigned char copied = BitBlt( hDC, 0, 0, width, height, fMemDC, 0, 0, SRCCOPY );
	ReleaseDC( field_0010, hDC );
	SelectObject( fMemDC, hOldBitmap );
	return copied;
}

// FUNCTION: STARFLEETOP 0x006b2c70
unsigned char tGDISurfMgr::mCopyToFront( const tGLRectI &destRect, const tGLRectI &sourceRect, tGLSurface *surface, unsigned char )
{
	if ( !surface )
	{
		surface = field_000c;
		if ( !surface )
		{
			field_0004 = 3;
			return 0;
		}
	}

	if ( surface->mGetLockCnt() > 0 )
		return 0;

	HBITMAP hBitmap = (HBITMAP)surface->mGetOSSpecificPtr();
	if ( !hBitmap )
	{
		field_0004 = 13;
		return 0;
	}

	HGDIOBJ hOldBitmap = SelectObject( fMemDC, hBitmap );
	HDC hDC = GetDC( field_0010 );
	unsigned char copied;

	if ( RectWidth( sourceRect ) == RectWidth( destRect ) && RectHeight( sourceRect ) == RectHeight( destRect ) )
	{
		copied = BitBlt( hDC, destRect.left, destRect.top, RectWidth( destRect ), RectHeight( destRect ),
			fMemDC, sourceRect.left, sourceRect.top, SRCCOPY );
	}
	else
	{
		copied = StretchBlt( hDC, destRect.left, destRect.top, RectWidth( destRect ), RectHeight( destRect ),
			fMemDC, sourceRect.left, sourceRect.top, RectWidth( sourceRect ), RectHeight( sourceRect ), SRCCOPY );
	}

	ReleaseDC( field_0010, hDC );
	SelectObject( fMemDC, hOldBitmap );
	return copied;
}

// FUNCTION: STARFLEETOP 0x006b2e40
tGLSurface *tGDISurfMgr::mCreateSurface( const tGLPixFmt &pixFmt, unsigned int kWidth, unsigned int kHeight, unsigned char bMakeNative )
{
	if ( !bMakeNative )
		return ( (tGLSurfMgr *)this )->tGLSurfMgr::mCreateSurface( pixFmt, kWidth, kHeight, bMakeNative );

	unsigned long rMask, gMask, bMask;
	unsigned int kBitDepth = pixFmt.field_0038;
	// HYPOTHESIS: the original called an inline accessor of tGLPixFmt in each case; its header
	// declares none. Comparing the member itself makes the compiler share the constant 8.
	tGLPixFmt::ePixFmtID id;

	switch ( kBitDepth )
	{
	case 8:
		id = pixFmt.field_0034;
		if ( id != 1 )
		{
			field_0004 = 7;
			return 0;
		}
		bMask = 0;
		gMask = 0;
		rMask = 0;
		break;
	case 16:
		id = pixFmt.field_0034;
		if ( id != 2 )
		{
			field_0004 = 7;
			return 0;
		}
		bMask = 0x1f;
		gMask = 0x3e0;
		rMask = 0x7c00;
		break;
	case 24:
		id = pixFmt.field_0034;
		if ( id != 7 )
		{
			field_0004 = 7;
			return 0;
		}
		bMask = 0xff;
		gMask = 0xff00;
		rMask = 0xff0000;
		break;
	case 32:
		id = pixFmt.field_0034;
		if ( id != 8 )
		{
			field_0004 = 7;
			return 0;
		}
		bMask = 0xff;
		gMask = 0xff00;
		rMask = 0xff0000;
		break;
	default:
		field_0004 = 7;
		return 0;
	}

	if ( kWidth == 0 )
	{
		field_0004 = 8;
		return 0;
	}

	if ( kHeight == 0 )
	{
		field_0004 = 9;
		return 0;
	}

	unsigned int bytesPerPixel = kBitDepth >> 3;
	long pitch = ( ( kBitDepth * kWidth + 31 ) & ~31 ) >> 3;

	if ( !fMemDC )
	{
		HDC hDC = GetDC( NULL );
		fMemDC = CreateCompatibleDC( hDC );
		ReleaseDC( NULL, hDC );
		if ( !fMemDC )
			return 0;
	}

	unsigned long imageSize = pitch * bytesPerPixel * kHeight;

	struct
	{
		BITMAPINFOHEADER bmiHeader;
		union
		{
			RGBQUAD bmiColors[256];
			unsigned long bmiMasks[3];
		};
	} bmpInfo;

	memset( &bmpInfo, 0, sizeof( bmpInfo ) );
	bmpInfo.bmiHeader.biSize = sizeof( BITMAPINFOHEADER );
	bmpInfo.bmiHeader.biWidth = kWidth;
	bmpInfo.bmiHeader.biHeight = -(long)kHeight;
	bmpInfo.bmiHeader.biPlanes = 1;
	bmpInfo.bmiHeader.biBitCount = (WORD)kBitDepth;
	bmpInfo.bmiHeader.biSizeImage = imageSize;

	RGBQUAD aRGB[256];

	switch ( kBitDepth )
	{
	case 8:
	{
		bmpInfo.bmiHeader.biCompression = BI_RGB;
		bmpInfo.bmiHeader.biClrUsed = 256;
		bmpInfo.bmiHeader.biClrImportant = 256;

		struct
		{
			WORD palVersion;
			WORD palNumEntries;
			PALETTEENTRY palPalEntry[256];
		} sysPal = { 0x300, 256 };

		HDC hDC = GetDC( NULL );
		GetSystemPaletteEntries( hDC, 0, 256, sysPal.palPalEntry );
		ReleaseDC( NULL, hDC );

		for ( int i = 0; i < 256; i++ )
		{
			BYTE red = sysPal.palPalEntry[i].peRed;
			BYTE green = sysPal.palPalEntry[i].peGreen;
			BYTE blue = sysPal.palPalEntry[i].peBlue;

			bmpInfo.bmiColors[i].rgbRed = red;
			aRGB[i].rgbRed = red;
			bmpInfo.bmiColors[i].rgbGreen = green;
			aRGB[i].rgbGreen = green;
			bmpInfo.bmiColors[i].rgbBlue = blue;
			aRGB[i].rgbBlue = blue;
			bmpInfo.bmiColors[i].rgbReserved = 0;
		}
		break;
	}
	case 24:
		bmpInfo.bmiHeader.biCompression = BI_RGB;
		bmpInfo.bmiHeader.biClrUsed = 0;
		bmpInfo.bmiHeader.biClrImportant = 0;
		break;
	case 16:
	case 32:
		bmpInfo.bmiHeader.biCompression = BI_RGB;
		bmpInfo.bmiHeader.biClrUsed = 0;
		bmpInfo.bmiHeader.biClrImportant = 0;
		bmpInfo.bmiMasks[0] = bMask;
		bmpInfo.bmiMasks[1] = gMask;
		bmpInfo.bmiMasks[2] = rMask;
		break;
	}

	void *pBmpBits = 0;
	HBITMAP hBitmap = CreateDIBSection( fMemDC, (BITMAPINFO *)&bmpInfo, DIB_RGB_COLORS, &pBmpBits, NULL, 0 );
	if ( !hBitmap )
	{
		field_0004 = 7;
		return 0;
	}

	tGDISurface *surface = new tGDISurface( hBitmap, pixFmt, kWidth, kHeight, pitch, pBmpBits );
	if ( !surface )
	{
		DeleteObject( hBitmap );
		field_0004 = 4;
		return 0;
	}

	field_0004 = 0;
	return surface;
}

// HYPOTHESIS: a file static (0x00c7c5f8), the one manager dmpCreateGDISurfMgr returns.
static tGDISurfMgr *gSurfMgr;

// FUNCTION: STARFLEETOP 0x006b3200
void tGDISurfMgr::mTrueRelease()
{
	delete this;
	gSurfMgr = NULL;
}

// FUNCTION: STARFLEETOP 0x006b3260
tGLSurfMgr *dmpCreateGDISurfMgr()
{
	if (!gSurfMgr)
		gSurfMgr = new tGDISurfMgr;
	if (gSurfMgr)
		gSurfMgr->mAddRef();
	return (tGLSurfMgr *)gSurfMgr;
}
