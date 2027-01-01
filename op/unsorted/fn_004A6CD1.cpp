// Unit:      unsorted/fn_004A6CD1.cpp
// Functions: 0x004a6cd1 to 0x004a6cd1, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <vector>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_00426ca8.h"
#include "unsorted/fn_004255b5_class.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tScienceOfficerSystem.h"

extern tEntityMgr g_008e1060;
extern fn_004255b5_class g_008f5170;
extern char g_00917e74;
extern int g_00850390[14];	// HYPOTHESIS: the distance at which each level starts, in ascending order

// HYPOTHESIS: a global matrix at 0x00917de8; its name is not known.
// FUNCTION: STARFLEETOP 0x004a6cae
// FUNCTION: STARFLEETOP 0x004a6cbf
tMatrix gMatrix_00917de8;

// HYPOTHESIS: how little the player's side knows of a ship, 0 (all) to 13 (nothing): the best
// level that any ship of the player's team, or of a team whose relation is 2 or 3, has of it,
// from the distance and the science officer.
// FUNCTION: STARFLEETOP 0x004a6cd1
long fn_004a6cd1( void *aShip )
{
	tEntityShip *ship = (tEntityShip *)aShip;
	int level = 12;
	int best = 13;

	if ( ship )
	{
		if ( !g_00917e74 )
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( player )
			{
				int team = player->fTeam;
				tObject_00426ca8 *side = (tObject_00426ca8 *)gObject_0090be60->fn_00426f1a( team );
				for ( int i = 0; i != 20; i++ )
				{
					if ( i == team || side->field_0x10[i] == 3 || side->field_0x10[i] == 2 )
					{
						std::vector<int> *ships = gObject_0090be60->fn_00426f1a( i );
						for ( std::vector<int>::iterator it = ships->begin(); it != ships->end(); it++ )
						{
							if ( level == 13 )
								level = 12;
							tEntity *entity = g_008e1060.mFindID( *it );
							if ( entity )
							{
								if ( ship->field_870 == 0x18 || ship->field_870 == 0x1a )
								{
									level = 12;
									if ( best >= level )
										best = level;
								}
								if ( g_008f5170.fn_00425a18( entity, ship, 0 ) )
								{
									float distance = g_008e1060.mGetDistanceFromEntities( entity, ship );
									tEntityShip *other = (tEntityShip *)g_008e1060.fn_004249c0( entity );
									if ( other )
									{
										tScienceOfficerSystem *officer = (tScienceOfficerSystem *)( (tShipSystems *)other->field_ad4 )->vfunction83();
										if ( officer )
										{
											float skill = officer->fn_0043c955();
											float factor = 0.2f;
											switch ( officer->vfunction101() )
											{
											case 1:
												factor *= 1.1f;
												break;
											case 2:
											case 3:
												factor *= 1.3f;
												break;
											case 4:
												factor *= 1.4f;
												break;
											case 5:
												factor *= 1.5f;
												break;
											}
											distance *= 1.0f - factor * skill;
										}
									}
									int range = (int)distance;
									while ( range <= g_00850390[level] && level >= 0 )
										level--;
									level++;
									if ( other )
									{
										tScienceOfficerSystem *officer = (tScienceOfficerSystem *)( (tShipSystems *)other->field_ad4 )->vfunction83();
										if ( officer )
										{
											switch ( officer->vfunction101() )
											{
											case 1:
												level++;
												break;
											case 4:
												level--;
												break;
											case 5:
												level -= 2;
												break;
											}
										}
									}
									if ( level < 0 )
										level = 0;
									else if ( level > 13 )
										level = 13;
								}
								else
									level = 13;
							}
							if ( best > level )
								best = level;
						}
					}
				}
			}
			else
				best = ship->vfunction70();
		}
		else
			best = 0;
	}
	return best;
}
