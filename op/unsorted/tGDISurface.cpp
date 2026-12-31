#include <new>

#include "unsorted/tGDISurface.h"
#include "unsorted/tGDISurfMgr.h"
#include "unsorted/tOSDisplayMgr.h"

extern tOSDisplayMgr &gOSDisplayMgr;    // 0x00c7c680

// HYPOTHESIS: tGLPixFmt's destructor is inline in the original, which stores its vtable
// (0x007959d8) here; tGLPixFmt.h only declares it, so this body calls it.
// FUNCTION: STARFLEETOP 0x006b26a0
// FUNCTION: STARFLEETOP 0x006b26c0
tGDISurface::~tGDISurface()
{
	if ( field_0064 != NULL )
		delete [] field_0064;

	if ( field_0060 != NULL )
		DeleteObject( field_0060 );

	if ( field_0068 != NULL )
		DeleteDC( field_0068 );
}

// FUNCTION: STARFLEETOP 0x006b2710
const tGLRgbQuad *tGDISurface::mGetPalette()
{
	return field_0064;
}

// FUNCTION: STARFLEETOP 0x006b2720
unsigned char tGDISurface::mSetPaletteEntries( unsigned long start, unsigned long count, const tGLRgbQuad *entries )
{
	RGBQUAD colorTable[256];

	if ( field_0064 == NULL || start + count > 256 )
		return 0;

	for ( unsigned long i = start; i < start + count; i++, entries++ )
	{
		field_0064[i] = *entries;
		colorTable[i].rgbBlue = entries->field_0x00;
		colorTable[i].rgbGreen = entries->field_0x01;
		colorTable[i].rgbRed = entries->field_0x02;
		colorTable[i].rgbReserved = 0;
	}

	return SetDIBColorTable( field_0068, start, count, &colorTable[start] );
}

// FUNCTION: STARFLEETOP 0x006b27c0
unsigned char tGDISurface::mGetPaletteEntries( unsigned long start, unsigned long count, tGLRgbQuad *entries )
{
	RGBQUAD colorTable[256];

	if ( field_0064 == NULL || start + count > 256 )
		return 0;

	if ( !GetDIBColorTable( field_0068, start, count, &colorTable[start] ) )
		return 0;

	for ( unsigned long i = start; i < start + count; i++, entries++ )
	{
		entries->field_0x00 = colorTable[i].rgbBlue;
		entries->field_0x01 = colorTable[i].rgbGreen;
		entries->field_0x02 = colorTable[i].rgbRed;
		entries->field_0x03 = 0xff;
		field_0064[i] = *entries;
	}

	return 1;
}

// FUNCTION: STARFLEETOP 0x006b2860
unsigned char tGDISurfMgr::mEnumDispModes( unsigned char (*callback)( int, int, int, void * ), void *data )
{	if ( !gOSDisplayMgr.mInit() )
		return 0;

	return gOSDisplayMgr.mEnumDispModes( callback, data );
}
