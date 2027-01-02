// Unit:      unsorted/tShipSystemsFighter_00444D81.cpp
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
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tWeaponMgr__tWeaponCreator.h"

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

// HYPOTHESIS: the object the pointer at 0x0096908c names; tFleetEntry.cpp, tFleetPanel.cpp and
// tSensorGroupSystem.cpp declare it in their own units. Slot 4 plays a named sound.
class fn_0096908c_SoundObject
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5(const char* name, int param_2, const char* param_3, float param_4);
};
extern fn_0096908c_SoundObject* g_0096908c;
extern const char g_sz0079cc70[];
extern float g_00795bf0;

// HYPOTHESIS: the object vfunction79 returns has a flag at +0x105 handed on inverted to
// vfunction144; m6ec is the fighter's entity (slot 61 of a ship entity, fID at +0x1c). The
// first parameter is not used; the second makes every weapon in slots 0x31..0x48 count, not
// only those flagged at +0x136.
// FUNCTION: STARFLEETOP 0x00444dfa
void tShipSystemsFighter::vfunction19( int param_1, char param_2 )
{
    char* p = (char*)vfunction79();
    if ( p != 0 )
        vfunction144( p[0x105] == 0 );
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = ((tBaseWeapon**)m5c4)[i];
        if ( weapon != 0 && ( param_2 || weapon->pad_136[0] ) && weapon->vfunction136( 0 ) == 0 )
        {
            ((tObject_0042496f*)m6ec)->vfunction61();
            tID id = ((tEntity*)m6ec)->fID;
            if ( gObject_008e1060.fn_00525081() == id )
                g_0096908c->vfunction5( "WeaselWarning", 2, g_sz0079cc70, g_00795bf0 );
            tObject_0043c0f2* object = (tObject_0043c0f2*)vfunction80();
            if ( object != 0 )
                object->fn_0043c0f2();
        }
    }
    static fn_0040ce21_type marker( "WooshKa!" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00444eee _$E16

// FUNCTION: STARFLEETOP 0x00444eef
tBaseWeapon* tShipSystemsFighter::vfunction56( int param_1, int param_2, int param_3, int param_4, int param_5, int param_6 )
{
    static fn_0040ce21_type marker( "tShipSystemsFighter::mNewWeapon" );
    if( param_2 < 0 )
        return 0;
    tBaseWeapon* weapon = g_0092f278.fn_004ebbd0( param_1, g_00841ddc[param_2], param_3, param_4, param_5, param_6 );
    if( weapon == 0 )
        return 0;
    m44.vfunction22( weapon );
    weapon->vfunction12( param_2 );
    weapon->field_f0 = param_5;
    ((tBaseWeapon**)m5c4)[param_5] = weapon;
    if( weapon->vfunction27() == true )
        vfunction119();
    if( weapon->vfunction29() == true )
    {
        // HYPOTHESIS: slot 28 says that the weapon is a drone rack.
        tDroneRack* rack = (tDroneRack*)weapon;
        if( rack->vfunction129() == 1 )
        {
            rack->field_4bc = 2;
            rack->fn_004db152();
        }
        else if( rack->vfunction129() == 2 )
        {
            rack->field_4bc = 3;
            rack->fn_004db152();
        }
        rack->fn_004db077( param_3 );
    }
    vfunction39();
    return weapon;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00444fe9 _$E18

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
