// tBmpSurf, a surface over a locked tTexBmp's pixels (name from RTTI).

#include "unsorted/tBmpSurf.h"

// FUNCTION: STARFLEETOP 0x006a4690
tBmpSurf::tBmpSurf( tTexBmp &bmp )
	: field_64( 0 ), field_68( 0 )
{
	mSetSurfaceDesc( bmp );
}
