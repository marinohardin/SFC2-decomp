// Unit:      unsorted/tShipSystemsExt_0044A16C.cpp
// Functions: 0x0044a16c to 0x0044aed3, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetMsg_kUpdateInternals.h"
#include "unsorted/fn_0040ce21_type.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/fn_004572d6_Object.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079d520[];
extern float g_00795bf0;
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
extern float g_00799ed0;
extern float g_00795620;


// The class is in unsorted/tEngineGroupSystem.h; empty lines keep the line numbers.
#include "unsorted/tEngineGroupSystem.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/c_0046aa10_msg.h"




// FUNCTION: STARFLEETOP 0x0044a16c
void tShipSystemsExt::vfunction15( tNetMsg_kUpdateInternals* msg )
{
    tSFCStream& stream = msg->fStream;
    while ( stream.mGetReadSize() > 0 )
    {
        int flags = 1;
        if ( ( msg->fField04 & 4U ) > 0 )
        {
            flags = 5;
        }
        long id = fn_00452f97( stream, msg->fField04, flags );
        if ( id == 1 )
        {
            fn_00449c3a( stream, msg->fField04 );
        }
        else
        {
            tIndividualShipSystem* system = m04.vfunction33( id );
            if ( system != 0 )
            {
                system->vfunction21( (int)&stream, msg->fField04 );
            }
        }
    }
    vfunction173();
    vfunction177();
}

// HYPOTHESIS: m6ac is the owning ship; the dword at m584 + 0x30 (+0x5b4) is a ship system.
// FUNCTION: STARFLEETOP 0x0044a1e4
bool tShipSystemsExt::vfunction17()
{
    if ( g_008e1060.fn_004235fa( ((tEntity*)m6ac)->fID ) )
    {
        tIndividualShipSystem* system = ((tIndividualShipSystem**)m584)[12];
        if ( system != 0 && system->vfunction56() < 1 )
        {
            return true;
        }
    }
    return false;
}

// HYPOTHESIS: true when some weapon in vfunction18's slots can fire; without param_1 only
// weapons whose byte at +0x136 is set count.
// FUNCTION: STARFLEETOP 0x0044a21d
bool tShipSystemsExt::vfunction21( bool param_1 )
{
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
        if ( weapon != 0 && ( param_1 || weapon->pad_136[0] ) && weapon->vfunction134()
             && weapon->vfunction130() && weapon->vfunction133() == 0 )
        {
            return true;
        }
    }
    return false;
}

// HYPOTHESIS: fires the weapons in slots 0x31..0x48 at param_1, all of them or only those flagged
// at +0x136; a shot gives away the ship's wild weasel (slots 59 and 61 of the ship entity). The
// object vfunction79 returns has a flag at +0x105 handed on inverted to vfunction144.
// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x0044a296
void tShipSystemsExt::vfunction19( int param_1, char param_2 )
{
    char* p = (char*)vfunction79();
    if ( p != 0 )
        vfunction144( p[0x105] == 0 );
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
        if ( weapon != 0 && ( param_2 || weapon->pad_136[0] ) )
        {
            switch ( weapon->vfunction136( param_1 ) )
            {
            case 0:
                {
                    if ( ((tPhysicalEntity*)m6ac)->vfunction59() >= 0 )
                    {
                        tID id = ((tEntity*)vfunction108())->fID;
                        if ( ((tObject_00525081*)&g_008e1060)->fn_00525081() == id )
                            g_0096908c->vfunction5( "WeaselWarning", 3, (long)g_0079d520, g_00795bf0 );
                        ((tPhysicalEntity*)m6ac)->vfunction61();
                    }
                    tObject_0043c0f2* object = (tObject_0043c0f2*)vfunction80();
                    if ( object != 0 )
                        object->fn_0043c0f2();
                }
                break;
            case 1:
                g_0084b47c->vfunction7( 0x73, -1 );
                break;
            case 2:
                g_0084b47c->vfunction7( 0x73, -1 );
                break;
            }
        }
    }
    static fn_0040ce21_type marker( "WooshKa!" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044a3df _$E15

// FUNCTION: STARFLEETOP 0x0044a3e0
// HYPOTHESIS: vfunction91's integer is the system in slot 24 of the table at m584; its slot 10
// adds to the level handed to the value objects and to the member list's slot 28.
void tShipSystemsExt::vfunction141( int param_1 )
{
    tIndividualShipSystem* system = (tIndividualShipSystem*)vfunction91();
    if ( system != 0 )
    {
        param_1 += system->vfunction11();
    }
    float level = (float)param_1;
    tMinMaxFloat* value = &m7b0;
    value->vfunction4( level );
    value = &m78c;
    value->vfunction4( level );
    value = &m7d4;
    value->vfunction4( level );
    value = &m840;
    value->vfunction4( level );
    value = &m7f8;
    value->vfunction4( level );
    value = &m864;
    value->vfunction4( level );
    value = &m888;
    value->vfunction4( level );
    value = &m81c;
    value->vfunction4( level );
    tIndividualShipSystemList* list = &m04;
    list->vfunction28( param_1 );
}

// FUNCTION: STARFLEETOP 0x0044a4c4
void tShipSystemsExt::vfunction10()
{
    vfunction22( m840 + m7d4 + m78c + m04.get_428() - m7f8 );
}

// FUNCTION: STARFLEETOP 0x0044a4f6
int tShipSystemsExt::vfunction4()
{
    return m94c;
}

// FUNCTION: STARFLEETOP 0x0044a4fe
void tShipSystemsExt::vfunction5()
{
    m94c = 0;
}

// FUNCTION: STARFLEETOP 0x0044a506
void tShipSystemsExt::vfunction6()
{
    if ( m94c != 1 )
    {
        fn_0044a756();
        if ( m6ac != 0 && (tEntity*)m6ac == g_008e1060.mGetPlayersControledEntity() )
        {
            g_p0096d5d8->fn_00510a85( 1 );
        }
    }
    m94c = 1;
    tShieldGroup* shields = dynamic_cast<tShieldGroup*>( ((tIndividualShipSystem**)m584)[28] );
    if ( shields != 0 )
    {
        shields->vfunction105();
    }
}

// FUNCTION: STARFLEETOP 0x0044a576
void tShipSystemsExt::vfunction7()
{
    tShieldGroup* shields = dynamic_cast<tShieldGroup*>( ((tIndividualShipSystem**)m584)[28] );
    if ( shields != 0 )
    {
        shields->vfunction106();
    }
}

// FUNCTION: STARFLEETOP 0x0044a5a1
void tShipSystemsExt::vfunction8()
{
    if ( m94c != 2 )
    {
        fn_0044a833();
        if ( m6ac != 0 && (tEntity*)m6ac == g_008e1060.mGetPlayersControledEntity() )
        {
            g_p0096d5d8->fn_00510a85( 0 );
        }
    }
    m94c = 2;
    tShieldGroup* shields = dynamic_cast<tShieldGroup*>( ((tIndividualShipSystem**)m584)[28] );
    if ( shields != 0 )
    {
        shields->vfunction105();
    }
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
        if ( weapon != 0 && weapon->vfunction56() > 0 )
        {
            weapon->pad_136[0] = 1;
            weapon->vfunction62();
        }
    }
    if ( !((vfunction33_result*)m6ac)->fn_0041021f() )
    {
        m964 = new fn_004572d6_Object;
        m964->field_0 = vfunction108();
        m964->fn_00457338( m94c );
    }
}

// FUNCTION: STARFLEETOP 0x0044a6d1
void tShipSystemsExt::vfunction9()
{
    tShieldGroup* shields = dynamic_cast<tShieldGroup*>( ((tIndividualShipSystem**)m584)[28] );
    if ( shields != 0 )
    {
        shields->vfunction106();
    }
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
        if ( weapon != 0 && weapon->vfunction56() > 0 )
        {
            weapon->pad_136[0] = 0;
            weapon->vfunction63();
        }
    }
}

// FUNCTION: STARFLEETOP 0x0044a756
void tShipSystemsExt::fn_0044a756()
{
    vfunction33_result* ship = (vfunction33_result*)m6ac;
    if ( ship == (vfunction33_result*)g_008e1060.mGetPlayersControledEntity() )
    {
        switch ( ship->field_86c )
        {
        case 0:
            g_0084b47c->vfunction7( 0x62, ship->field_1c );
            break;
        case 1:
            g_0084b47c->vfunction7( 0x64, ship->field_1c );
            break;
        case 2:
            g_0084b47c->vfunction7( 0x66, ship->field_1c );
            break;
        case 3:
            g_0084b47c->vfunction7( 0x6a, ship->field_1c );
            break;
        case 4:
            g_0084b47c->vfunction7( 0x68, ship->field_1c );
            break;
        case 5:
            g_0084b47c->vfunction7( 0x6c, ship->field_1c );
            break;
        case 6:
            g_0084b47c->vfunction7( 0x6f, ship->field_1c );
            break;
        case 7:
            g_0084b47c->vfunction7( 0x71, ship->field_1c );
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            g_0084b47c->vfunction7( 0x8f, ship->field_1c );
            break;
        default:
            g_0084b47c->vfunction7( 0x62, ship->field_1c );
            break;
        }
    }
}

// FUNCTION: STARFLEETOP 0x0044a833
void tShipSystemsExt::fn_0044a833()
{
    vfunction33_result* ship = (vfunction33_result*)m6ac;
    if ( ship == (vfunction33_result*)g_008e1060.mGetPlayersControledEntity() )
    {
        switch ( ship->field_86c )
        {
        case 0:
            g_0084b47c->vfunction7( 0x61, ship->field_1c );
            break;
        case 1:
            g_0084b47c->vfunction7( 0x63, ship->field_1c );
            break;
        case 2:
            g_0084b47c->vfunction7( 0x65, ship->field_1c );
            break;
        case 3:
            g_0084b47c->vfunction7( 0x69, ship->field_1c );
            break;
        case 4:
            g_0084b47c->vfunction7( 0x67, ship->field_1c );
            break;
        case 5:
            g_0084b47c->vfunction7( 0x6b, ship->field_1c );
            break;
        case 6:
            g_0084b47c->vfunction7( 0x6e, ship->field_1c );
            break;
        case 7:
            g_0084b47c->vfunction7( 0x70, ship->field_1c );
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            g_0084b47c->vfunction7( 0x8e, ship->field_1c );
            break;
        default:
            g_0084b47c->vfunction7( 0x61, ship->field_1c );
            break;
        }
    }
}

// FUNCTION: STARFLEETOP 0x0044a910
void tShipSystemsExt::vfunction16()
{
    vfunction173();
    vfunction177();
}

// HYPOTHESIS: the byte at +0x136 of a weapon is a flag (tMultiplePanel reads it too); slots
// 0x31..0x48 of the table at m584 (vfunction148's range) hold the weapons.
// FUNCTION: STARFLEETOP 0x0044a927
void tShipSystemsExt::vfunction18( bool param_1 )
{
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
        if ( weapon != 0 )
        {
            weapon->pad_136[0] = param_1;
        }
    }
}

// HYPOTHESIS: the target id at weapon +0xec is set on every weapon in the slots vfunction18 walks.
// FUNCTION: STARFLEETOP 0x0044a963
void tShipSystemsExt::vfunction20( int param_1 )
{
    for ( int i = 0x31; i < 0x49; i++ )
    {
        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
        if ( weapon != 0 )
        {
            weapon->fTarget = param_1;
        }
    }
}

// HYPOTHESIS: the request is clamped to the whole part of vfunction3's value, plus one when
// vfunction2's whole part is higher, then handed to m7b0 and its value returned.
// FUNCTION: STARFLEETOP 0x0044a99f
float tShipSystemsExt::vfunction22( float param_1 )
{
    static fn_0040ce21_type marker( "I want it this much!" );
    float level = (float)(int)vfunction3();
    if ( (float)(int)vfunction2() > level )
        level++;
    if ( param_1 > level )
        param_1 = level;
    tMinMaxFloat* value = &m7b0;
    value->vfunction3( param_1 );
    if ( (float)m7b0 == (float)m78c && (float)m78c != param_1 )
        m6c0 = g_00c7c148;
    return m7b0.m18;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044aa6d _$E17

// FUNCTION: STARFLEETOP 0x0044aa6e
float tShipSystemsExt::vfunction23( float param_1 )
{
    static fn_0040ce21_type marker( "I want to go this fast!" );
    if ( param_1 > g_00799ed0 )
        param_1 = g_00799ed0;
    tMinMaxFloat* value = &m768;
    value->vfunction3( param_1 );
    value->vfunction3( (float)m768 );
    float scale = ((tPhysicalEntity*)m6ac)->vfunction55();
    if ( scale == 0.0f )
        scale = 1;
    vfunction22( scale * param_1 );
    return m768.m18;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044ab18 _$E19

// FUNCTION: STARFLEETOP 0x0044ab19
void tShipSystemsExt::vfunction174()
{
    m740 = vfunction151();
}

// FUNCTION: STARFLEETOP 0x0044ab2c
void tShipSystemsExt::vfunction173()
{
    float current = (float)vfunction151();
    float full = (float)m740;
    if ( full != 0.0f )
    {
        tMinMaxFloat* value = &m8ac;
        value->vfunction3( current / full );
    }
    else
    {
        tMinMaxFloat* value = &m8ac;
        value->vfunction3( g_00795620 );
    }
    int count = 0;
    for ( int i = 0x31; i < 0x49; i++ )
    {
        if ( ((tIndividualShipSystem**)m584)[i] != 0 )
            count++;
    }
    if ( count > 4 )
        m9b8 = 1.0f;
    else
        m9b8 = 0.5f;
}

// FUNCTION: STARFLEETOP 0x0044abb8
void tShipSystemsExt::vfunction177()
{
    tEngineGroupSystem* engines = dynamic_cast<tEngineGroupSystem*>( ((tIndividualShipSystem**)m584)[18] );
    if ( engines != 0 )
    {
        float current = engines->vfunction85();
        float full = engines->vfunction86();
        // HYPOTHESIS: slot 1 takes a float here; tValue declares a long, so this uses the float view.
        ((fn_004c45e5_value*)&m918)->vfunction2( current );
        if ( full != 0.0f )
        {
            float ratio = current / full;
            tMinMaxFloat* value = &m8f4;
            value->vfunction3( ratio );
            return;
        }
    }
    tMinMaxFloat* value = &m8f4;
    value->vfunction3( g_00795620 );
}

// FUNCTION: STARFLEETOP 0x0044ac52
int tShipSystemsExt::vfunction142()
{
    int total = 0;
    static fn_0040ce21_type marker( "Coke, the breakfast of Champs" );
    for ( int i = 0; i < 0x4a; i++ )
    {
        tIndividualShipSystem* system = ((tIndividualShipSystem**)m584)[i];
        if ( system != 0 && (i < 0x1c || i > 0x22) )
            total += system->vfunction56();
    }
    return total;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044acb4 _$E21

// HYPOTHESIS: as tShipSystemsFighter::fn_004447ce (unsorted/tShipSystemsFighter_004447CE.cpp): the current speed
// (m78c) and the wanted one (m7b0) are capped to param_1, and the current speed moves toward the
// wanted one by at most 1 for each 100000 clock units since m6c0.
// FUNCTION: STARFLEETOP 0x0044acb5
float tShipSystemsExt::fn_0044acb5( float param_1, float param_2 )
{
    float speed = m78c.m18;
    float wanted = m7b0.m18;
    if( param_1 < speed )
        speed = param_1;
    if( param_1 < wanted )
    {
        wanted = param_1;
        tNetMsg_kAdjustSpeed msg;
        msg.field_0x4 = param_1 / ((tPhysicalEntity*)m6ac)->vfunction55();
        gNetControl.mQueueMsg( &msg, tNetMsg::kAdjustSpeedAbs, ((tPhysicalEntity*)m6ac)->fID, 250.0 );
    }
    if( wanted != speed )
    {
        double now = g_00c7c148;
        double last = m6c0;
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
            m6c0 = last;
            now -= 100000.0;
        }
    }
    m78c.vfunction3( speed );
    return param_1 - speed;
}

// HYPOTHESIS: param_1 is the energy left to hand out: the shield group (slot 28) takes its
// minimum level from it, which is added to two totals of the system list, and the rest is
// returned. With less than the minimum the shields are set to 0.
// FUNCTION: STARFLEETOP 0x0044ade9
float tShipSystemsExt::fn_0044ade9( float param_1, float param_2 )
{
    float left = param_1;
    tShieldGroup* shields = (tShieldGroup*)((tIndividualShipSystem**)m584)[28];
    if ( shields == 0 )
    {
        static tObject_0040ce21 marker( "where are the shields!" );
        return param_1;
    }
    float level = shields->vfunction95();
    if ( param_1 >= level )
    {
        if ( shields->field_58 )
        {
            shields->vfunction90( level );
            left = param_1 - level;
            tMinMaxFloat* value = &m04.m55c;
            value->vfunction3( level + value->m18 );
            value = &m04.m538;
            value->vfunction3( level + m04.m538.m18 );
        }
    }
    else
    {
        shields->vfunction90( 0.0f );
        shields->vfunction93( 0.0f );
    }
    return left;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044aed2 _$E23

// HYPOTHESIS: param_1 is the energy left to hand out and param_2 the time step: the shield group
// (slot 28) gives back its level, takes the reinforcement asked for (m7f8) and is charged; the
// charge goes to m7d4, the reinforcement capacitor to m81c, and the rest is returned.
// FUNCTION: STARFLEETOP 0x0044aed3
float tShipSystemsExt::fn_0044aed3( float param_1, float param_2 )
{
    tShieldGroup* shields = (tShieldGroup*)((tIndividualShipSystem**)m584)[28];
    if ( shields == 0 )
    {
        static tObject_0040ce21 marker( "where are the shields!" );
        return param_1;
    }
    float level = shields->vfunction91();
    float left = param_1 + level;
    g_00967af4->vfunction4();
    if ( m7f8.m18 > 0.0f )
        shields->field_58 = true;
    if ( shields->field_58 )
    {
        if ( m7f8.m18 > 0.0f )
        {
            if ( (tEntity*)m6ac == g_008e1060.mGetPlayersControledEntity() && shields->vfunction91() < 0.0001 )
            {
                c_0046aa10_message msg;
                msg.id = 0x100c5;
                fn_0046aa2b( &msg );
            }
            shields->vfunction93( (float)m7f8 );
        }
        else
        {
            shields->vfunction93( 0.0f );
        }
    }
    else
    {
        shields->vfunction90( 0.0f );
        shields->vfunction93( 0.0f );
    }
    float charge = shields->vfunction85();
    if ( g_00967af4->vfunction4() )
        charge = level;
    if ( left >= charge )
    {
        shields->vfunction86( charge, param_2 );
        left -= charge;
        tMinMaxFloat* value = &m7d4;
        value->vfunction3( charge );
    }
    else
    {
        shields->vfunction86( left, param_2 );
        tMinMaxFloat* value = &m7d4;
        value->vfunction3( left );
        left = 0.0f;
    }
    float capacitor = shields->vfunction94();
    tMinMaxFloat* value = &m81c;
    value->vfunction3( capacitor );
    return left;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044b08f _$E25
