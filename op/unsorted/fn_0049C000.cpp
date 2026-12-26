// Unit:      unsorted/fn_0049C000.cpp
// Functions: 0x0049ca78 to 0x0049cb08, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tLyranRedicle.h"

extern char g_00917aa0;
// HYPOTHESIS: three crosshair texture handles.
extern long g_0084f060[3];

// FUNCTION: STARFLEETOP 0x0049ca78
void fn_0049ca78()
{
	if( !g_00917aa0 )
	{
		g_0084f060[0] = g_008cc620->vfunction2( "assets/textures/L-crosshair-bar.bmp", 1, 0, 0 );
		g_0084f060[1] = g_008cc620->vfunction2( "assets/textures/L-crosshair-bar-noise1.bmp", 1, 0, 0 );
		g_0084f060[2] = g_008cc620->vfunction2( "assets/textures/L-crosshair-bar-noise2.bmp", 1, 0, 0 );
	}
	g_00917aa0 = 1;
}
