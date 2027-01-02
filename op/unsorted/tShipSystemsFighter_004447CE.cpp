// Unit:      unsorted/tShipSystemsFighter_004447CE.cpp
// Functions: 0x004447ce to 0x004449dc, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kAdjustSpeed.h"
#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tArmorSystem.h"
#include "unsorted/tEngineGroupSystem.h"
#include "unsorted/tExcessDamageSystem.h"
#include "unsorted/tHullGroupSystem.h"
#include "unsorted/tOfficerGroupSystem.h"
#include "unsorted/tSensorGroupSystem.h"

extern tEntityMgr g_008e1060;
extern float g_0090bee0;

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

// HYPOTHESIS: param_1 is the speed the ship can reach. The current speed (m778) and the wanted
// one (m7e4) are capped to it, a lower wanted speed is sent over the network, and the current
// speed moves toward the wanted one by at most 1 for each 100000 clock units since m818.
// FUNCTION: STARFLEETOP 0x004447ce
float tShipSystemsFighter::fn_004447ce( float param_1, float param_2 )
{
    float speed = m778.m18;
    float wanted = m7e4.m18;
    if( param_1 < speed )
        speed = param_1;
    if( param_1 < wanted )
    {
        wanted = param_1;
        tNetMsg_kAdjustSpeed msg;
        msg.field_0x4 = param_1 / ((tPhysicalEntity*)m6ec)->vfunction55();
        gNetControl.mQueueMsg( &msg, tNetMsg::kAdjustSpeedAbs, ((tPhysicalEntity*)m6ec)->fID, 250.0 );
    }
    if( wanted != speed )
    {
        double now = g_00c7c148;
        double last = m818;
        while( now > last + 100000.0 )
        {
            float change = wanted - speed;
            if( change < 0.0f )
            {
                if( change > -1.0 )
                    speed += change;
                else
                    speed -= 1.0f;
            }
            else
            {
                if( change < 1.0 )
                    speed += change;
                else
                    speed += 1.0f;
            }
            last = g_00c7c148;
            m818 = last;
            now -= 100000.0;
        }
    }
    m778.vfunction3( speed );
    return param_1 - speed;
}

// HYPOTHESIS: the block at m5c4 holds 24 object pointers from +0xc4 (the address
// vfunction58 returns), and the argument is stored at +0xec of each one present; the
// objects' type is not recovered.
// FUNCTION: STARFLEETOP 0x00444902
void tShipSystemsFighter::vfunction20( int param_1 )
{
    char** entry = (char**)( m5c4 + 0xc4 );
    for( int i = 0; i < 24; i++ )
    {
        if( entry[i] != 0 )
            *(int*)( entry[i] + 0xec ) = param_1;
    }
}

// HYPOTHESIS: m6ec is the owning ship. The object at +0x478 (+0x434 in m44) is taken as a
// tMinMaxFloat: the exe pushes a float zero to its slot 2 (+0x8), tMinMaxFloat's first float slot.
// FUNCTION: STARFLEETOP 0x00444926
void tShipSystemsFighter::vfunction50()
{
    if ( g_008e1060.fn_004235fa( ((tEntity*)m6ec)->fID ) )
    {
        float speed = vfunction2();
        float frame = g_0090bee0;
        float rate = 0.0f;
        (&m44.m434)->vfunction3( 0.0f );
        speed = m44.vfunction29( speed, &rate, frame );
        speed = fn_004447ce( speed, frame );
        m44.vfunction30( speed, &rate, frame, 0 );
    }
    else
    {
        float speed = vfunction2();
        fn_004447ce( speed, g_0090bee0 );
    }
}

// Makes the system of kind param_1 from param_4 records at param_3 and keeps it as number
// param_2. HYPOTHESIS: the kinds the empty cases name are systems a fighter does not have.
// FUNCTION: STARFLEETOP 0x004449dc
tIndividualShipSystem* tShipSystemsFighter::vfunction55( int param_1, int param_2, int* param_3, int param_4 )
{
    static fn_0040ce21_type marker( "New Fighter." );
    tIndividualShipSystem* system = 0;
    switch( param_1 )
    {
    case 0x42:
        system = new tHullGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x60:
        system = new tExcessDamageSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        m808 = system->vfunction10();
        (&m7c0)->vfunction3( 100.0f );
        break;
    case 0x41:
        system = new tArmorSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x48:
        system = new tEngineGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x59:
        system = new tSensorGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x62:
        {
            static fn_0040ce21_type officer( "Officer on Deck!" );
            system = new tOfficerGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        }
        break;
    case 0x36:
        break;
    case 0x3d:
        break;
    case 0x3e:
        break;
    case 0x46:
        break;
    case 0x47:
        break;
    case 0x4e:
        break;
    case 0x4f:
        break;
    case 0x53:
        break;
    case 0x54:
        break;
    case 0x55:
        break;
    case 0x56:
        break;
    case 0x5d:
        break;
    default:
        return 0;
    }
    if( !system )
        return 0;
    ((tIndividualShipSystem**)m5c4)[ param_2 ] = system;
    (&m44)->vfunction22( system );
    vfunction39();
    return system;
}

// The exit destructor of `officer`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00444d7f _$E16

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00444d80 _$E15
