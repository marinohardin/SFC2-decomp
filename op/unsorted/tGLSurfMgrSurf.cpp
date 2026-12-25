//	tGLSurfMgrSurf.cpp: tGLSurfMgrSurf, the system memory surface tGLSurfMgr creates (name from
//	RTTI).
// Evidence:  class (original file unknown)

#include "unsorted/tGLSurfMgrSurf.h"

// The class is in unsorted/tGLSurfMgrSurf.h; empty lines keep the line numbers.












// FUNCTION: STARFLEETOP 0x006a7950
tGLSurfMgrSurf::tGLSurfMgrSurf( const tGLPixFmt &format, unsigned int width, unsigned int height )
{
	field_0064 = 0;
	if ( width && height && format.field_0034 && format.field_0038 )
	{
		unsigned long pitch =( ( format.field_0038 * width + 31 ) >> 3 ) & ~3;
		unsigned char *bits = new unsigned char[ pitch * height ];
		if ( bits )
		{
			if ( mSetSurfaceDesc( format, width, height, pitch, bits ) )
				field_0064 = bits;
		}
	}
}

// FUNCTION: STARFLEETOP 0x006a7a20
// FUNCTION: STARFLEETOP 0x006a7a40
inline tGLSurfMgrSurf::~tGLSurfMgrSurf()    // HYPOTHESIS: inline, as it lies between ??_G and the inline slot 22 in the original
{
	if ( field_0064 )
	{
		delete field_0064;
		field_0064 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x006a7ab0
inline unsigned char tGLSurfMgrSurf::mSetSurfaceDesc( const tGLPixFmt &format, unsigned int width, unsigned int height, long pitch, void *bits )
{
	unsigned char result = tSysMemSurf::mSetSurfaceDesc( format, width, height, pitch, bits, 0, 0x100 );
	if ( field_0064 && field_58 != field_0064 )
	{
		delete field_0064;
		field_0064 = 0;
	}
	return result;
}
