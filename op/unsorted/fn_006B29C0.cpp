//	fn_006B29C0.cpp: tGDISurfMgr members of the 0x006b2000 page.
// Evidence:  page (original file unknown)

#include "unsorted/tGDISurfMgr.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLSurfMgr.h"
#include "unsorted/tOSDisplayMgr.h"

extern tOSDisplayMgr &gOSDisplayMgr;    // 0x00c7c680

// HYPOTHESIS: the original inlines an empty ~tGLPixFmt here; the header only declares it, so
// this build calls it on each exit.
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
	if ( field_000c == 0 )
	{
		mDone();
		return 0;
	}
	return 1;
}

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

// FUNCTION: STARFLEETOP 0x006b2b30
void tGDISurfMgr::mDone()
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
