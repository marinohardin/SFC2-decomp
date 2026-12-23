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
