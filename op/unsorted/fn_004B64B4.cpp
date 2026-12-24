// Unit:      unsorted/fn_004B64B4.cpp
// Functions: 0x004b64b4 to 0x004b65af, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00919f00_object.h"
#include "unsorted/tBmpSurf.h"
#include "unsorted/tTexBmpZip.h"
#include "unsorted/tTexMgrBmp.h"

extern tZipInfoMgr g_008e0678;
extern const tGLRgbQuad g_007a1680;
extern const tGLRgbQuad g_007a1684;
extern const tGLRgbQuad g_007a1688;

// Loads the icon grid and packs the three colours for the surface's pixel format.
// FUNCTION: STARFLEETOP 0x004b64b4
void fn_00919f00_object::fn_004b64b4( tGLSurface *surface )
{
	fn_004b6642();
	tTexBmpZip bmp( &g_008e0678 );
	if( bmp.mInit( "assets/bitmaps/ui/off-scr-icon-grid.bmp" ) )
	{
		tBmpSurf frame( bmp );
		tGLSprite *sprite = &field_00;
		sprite->mSetImageData( surface->mGetPixFmt(), &frame, 1, 0 );
		sprite->mSetRefPt( 0, 0 );
	}
	const tGLPixFmt &format = surface->mGetPixFmt();
	field_74 = format( g_007a1688 );
	field_78 = format( g_007a1680 );
	field_7c = format( g_007a1684 );
}
