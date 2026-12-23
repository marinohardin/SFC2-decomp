#include "unsorted/tGDISurface.h"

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
