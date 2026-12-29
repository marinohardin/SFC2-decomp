// Unit:      unsorted/tEntity_Seeker_0041EE42.cpp
// Functions: 0x0041ee42 to 0x0041ee42, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tDroneRack.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: reports the first drone rack aboard the seeker's target ship: its type and the two
// bytes that pick its drone.
// FUNCTION: STARFLEETOP 0x0041ee42
void tEntity_Seeker::fn_0041ee42( unsigned char *a, char *b, char *c )
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f( field_0x1c4 );
	if ( ship )
	{
		tDroneRack **weapons = (tDroneRack **)ship->field_ad4->vfunction57();
		for ( int i = 0; i < 25; i++ )
		{
			if ( weapons[i] )
			{
				int type = weapons[i]->fWeaponType;
				if ( type >= 0x25 && type <= 0x2f )
				{
					tDroneRack *rack = weapons[i];
					*b = rack->field_470;
					*c = rack->field_471;
					*a = type;
					return;
				}
			}
		}
	}
}
