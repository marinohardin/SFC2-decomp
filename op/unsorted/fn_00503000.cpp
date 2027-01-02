#include <math.h>
#include "unsorted/fn_0040ce21_type.h"

// The class is in unsorted/tFx_PPDWave.h; empty lines keep the line numbers.
#include "unsorted/tFx_PPDWave.h"






// FUNCTION: STARFLEETOP 0x005032f7
tFx_PPDWave* fn_005032f7()
{
	static fn_0040ce21_type marker("Let's haul it!");
	return new tFx_PPDWave;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00503353 _$E2

#include "unsorted/fn_008cc620_object.h"










extern char g_00967479;
extern long g_009672d0;
extern long g_009672d4;

// HYPOTHESIS: 64 cells of five floats: two points (the first a little wider) and a brightness.
struct fn_00503354_Cell
{
	float field_00;
	float field_04;
	float field_08;
	float field_0c;
	float field_10;
};
extern fn_00503354_Cell g_00966dd0[8][8];

// HYPOTHESIS: a point whose constructor takes both coordinates. The original keeps both on the
// floating-point stack until the root's argument is stored; plain float locals do not, nor does
// a point without a constructor, and double locals turn the constants into doubles.
struct fn_00503354_Point
{
	float x;
	float y;
	fn_00503354_Point( float aX, float aY ) : x( aX ), y( aY ) {}
};

// FUNCTION: STARFLEETOP 0x00503354
void fn_00503354()
{
	if( !g_00967479 )
	{
		g_009672d0 = g_008cc620->vfunction2( "assets/textures/ppd-wave.bmp", 1, 0, 0 );
		g_009672d4 = g_008cc620->vfunction2( "assets/textures/ppd-wave-hit.bmp", 1, 0, 0 );
		for( int i = 0; i < 8; i++ )
		{
			float y = ( i - 4 + 0.5f ) * 0.125f;
			for( int j = 0; j < 8; j++ )
			{
				float x = ( j - 4 + 0.5f ) * 0.125f;
				g_00966dd0[i][j].field_00 = x * 1.125f;
				g_00966dd0[i][j].field_04 = y;
				g_00966dd0[i][j].field_08 = x;
				g_00966dd0[i][j].field_0c = y;
				if( j == 0 || i == 0 || j == 7 || i == 7 )
					g_00966dd0[i][j].field_10 = 0.0f;
				else
				{
					fn_00503354_Point point( g_00966dd0[i][j].field_08, g_00966dd0[i][j].field_0c );
					g_00966dd0[i][j].field_10 = sqrt( 1.0f - ( point.x * point.x + point.y * point.y ) * 5.0f );
				}
			}
		}
	}
	g_00967479 = 1;
}
