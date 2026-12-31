#include <math.h>
#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/fn_008cc620_object.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004f1783
void fn_004f1783()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name other units use).
// FUNCTION: STARFLEETOP 0x004f1794
tMatrix gMatrix_00933f00;

extern char g_00934048;
extern long g_00857914;
extern long g_00857918;

// HYPOTHESIS: 8 by 8 cells of three floats (x, y, height) from 0x00933c00.
extern float g_00933c00[8][8][3];

// FUNCTION: STARFLEETOP 0x004f1c94
void fn_004f1c94()
{
	if( !g_00934048 )
	{
		g_00857914 = g_008cc620->vfunction2( "assets/textures/esg-impact-long-1.bmp", 1, 0, 0 );
		g_00857918 = g_008cc620->vfunction2( "assets/textures/esg-impact-long-2.bmp", 1, 0, 0 );
		for( int i = 0; i < 8; i++ )
		{
			for( int j = 0; j < 8; j++ )
			{
				float y = (float)( i - 4 ) * 0.15f;
				float x = (float)( j - 4 ) * 0.15f;
				g_00933c00[i][j][2] = sqrt( 1.0f - x * x - y * y );
				// MATCH-ONLY: height stored by index, x and y through a cell pointer, which sets
				// the base the compiler picks for the reduced table pointer.
				float *p = g_00933c00[i][j];
				p[0] = x;
				p[1] = y;
			}
		}
	}
	g_00934048 = 1;
}
