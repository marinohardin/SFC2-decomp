// Unit:      unsorted/tNebula_GlobalExt.cpp
// Functions: 0x00508a36 to 0x00509077, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNebula_GlobalExt.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/tApp3dBase.h"	// tView3D
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: the six preset colours, three floats each.
extern tPoint3 g_00967ab8[6];
// HYPOTHESIS: an identity matrix (set as both the camera and the model matrix).
extern tMatrix g_00967b30;

// FUNCTION: STARFLEETOP 0x005089b6
tNebula_GlobalExt::tNebula_GlobalExt()
	: field_04( 0 ), field_08( -1 )
{
	field_10 = g_00967ab8[0];
	field_0c = 0.85f;
	field_1c = field_10 * field_0c;
}

// 0x00508a36, the deleting destructor, is not claimed: it calls ~tNebula_GlobalExt, which the linker folded into 0x00508a2f.

// FUNCTION: STARFLEETOP 0x00508a52
void tNebula_GlobalExt::fn_00508a52( tView3D *view )
{
	if ( field_04 ) {
		if ( field_08 < 0 ) {
			static tObject_0040ce21 marker( "YouGherMoe" );
			field_08 = g_008cc620->vfunction2( "assets/textures/skybgnd-mono.BMP", 1, 0, 0 );
		}

		tMatrix camera = view->mGetCameraMtx();
		unsigned char blend = view->mEnableGlobalBlend( 1 );
		unsigned int shade = view->mSetShadeMode( 3 );
		unsigned int cull = view->mSetCullMode( 0 );
		view->mSetCameraMtx( g_00967b30 );
		view->mSetModelMtx( g_00967b30 );
		view->mEnableZWriteAndTest( 0 );

		view->mEnableGlobalBlend( blend );
		view->mSetCullMode( cull );
		view->mSetShadeMode( shade );
		view->mSetCameraMtx( camera );
		view->mEnableZWriteAndTest( 1 );
	}
}

// FUNCTION: STARFLEETOP 0x00508f5a
void tNebula_GlobalExt::fn_00508f5a( unsigned char on )
{
	field_04 = on != 0;
}

// The linker folds this body with tNebula_GlobalExt slot 3 and tHelpMgr_SFC slot 10 (each reads
// the byte at +4); the exe's callers name tShipSystemMask's copy.
// FUNCTION: STARFLEETOP 0x00508f68
char tShipSystemMask::fn_00508f68()
{
	return field_0x4;
}

// FUNCTION: STARFLEETOP 0x00508f6c
void tNebula_GlobalExt::fn_00508f6c( int preset )
{
	if (preset > 5 || preset < 0) {
		preset = 0;
	}
	fn_00508fa7( g_00967ab8[preset].x, g_00967ab8[preset].y, g_00967ab8[preset].z );
}

// FUNCTION: STARFLEETOP 0x00508fa7
void tNebula_GlobalExt::fn_00508fa7( float r, float g, float b )
{
	field_10.mSet( r > 1.0f ? 1.0f : r < 0.0f ? 0.0f : r,
				   g > 1.0f ? 1.0f : g < 0.0f ? 0.0f : g,
				   b > 1.0f ? 1.0f : b < 0.0f ? 0.0f : b );
	field_1c = field_10 * field_0c;
}

// FUNCTION: STARFLEETOP 0x00509057
void tNebula_GlobalExt::fn_00509057( const float *colour )
{
	fn_00508fa7( colour[0], colour[1], colour[2] );
}

// FUNCTION: STARFLEETOP 0x00509077
void tNebula_GlobalExt::fn_00509077( float *colour )
{
	colour[0] = field_10.x;
	colour[1] = field_10.y;
	colour[2] = field_10.z;
}
