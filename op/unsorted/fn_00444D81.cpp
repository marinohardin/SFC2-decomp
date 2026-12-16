// Unit:      unsorted/fn_00444D81.cpp
// Functions: 0x00444d81 to 0x00444fea, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: a weapon range that the ship entity's cloak, if it has one, decides; m6ec is the
// fighter's entity and the looked-up object is a tEntityShip.
// FUNCTION: STARFLEETOP 0x00444fea
float tShipSystemsFighter::vfunction109( float param_1, int param_2 )
{
    tEntityShip* entity = (tEntityShip*)g_008e1060.fn_004249d3( ( (tEntity*)m6ec )->vfunction12() );
    if ( entity != 0 && entity->vfunction32() )
    {
        tCloakSystem* cloak = (tCloakSystem*)entity->vfunction33();
        return cloak->mDetermineCloakWeaponRange( param_1, param_2 );
    }
    return param_1;
}
