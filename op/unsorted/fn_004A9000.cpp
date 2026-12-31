// Unit:      unsorted/fn_004A9000.cpp
// Functions: 0x004a9f1d to 0x004a9f1d, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: a global tMatrix at 0x00917ec8; its name is not known.
// FUNCTION: STARFLEETOP 0x004a9efa
// FUNCTION: STARFLEETOP 0x004a9f0b
tMatrix g_00917ec8;

// HYPOTHESIS: what each selector value counts is not known; the five slots read the shuttle bay.
// FUNCTION: STARFLEETOP 0x004a9f1d
int fn_004a9f1d( long id, long which )
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( id );
	if( ship )
	{
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
		if( bay )
		{
			switch( which )
			{
			case 0:
				return bay->vfunction104();
			case 1:
				return bay->vfunction109();
			case 2:
				return bay->vfunction108();
			case 3:
				return bay->vfunction107();
			case 4:
				return bay->vfunction127();
			}
		}
	}
	return 0;
}
