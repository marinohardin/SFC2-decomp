// Unit:      unsorted/tMirakRedicle.cpp
// Functions: 0x0049d741 to 0x0049d798, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tTargetRedicle.h"

// The class named in RTTI (vftable 0x007a0c28). No constructor or destructor is declared, as for the
// other reticles.
class tMirakRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049d798
};

extern char g_00917bbc;
// HYPOTHESIS: the Mirak reticle texture handle.
extern long g_0084f154;

// HYPOTHESIS: the reticle object at 0x00917ad0.
// FUNCTION: STARFLEETOP 0x0049d741
tMirakRedicle g_00917ad0;

// FUNCTION: STARFLEETOP 0x0049d76d
void fn_0049d76d()
{
	if( !g_00917bbc )
	{
		g_0084f154 = g_008cc620->vfunction2( "assets/textures/MirakReticles.bmp", 1, 0, 0 );
	}
	g_00917bbc = 1;
}
