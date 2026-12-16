// Unit:      unsorted/fn_00444D81.cpp
// Functions: 0x00444d81 to 0x00444fea, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBaseWeapon.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: m5c4 is the table of system slots (tShipSystemsExt keeps one at m584); tells
// whether a weapon in slots 0x31..0x48 is ready, counting only those flagged at +0x136 unless
// param_1 is set.
// FUNCTION: STARFLEETOP 0x00444d81
bool tShipSystemsFighter::vfunction21( bool param_1 )
{
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m5c4)[i] );
        if ( weapon != 0 && ( param_1 || weapon->pad_136[0] ) && weapon->vfunction134()
             && weapon->vfunction130() && weapon->vfunction133() == 0 )
        {
            return true;
        }
    }
    return false;
}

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
