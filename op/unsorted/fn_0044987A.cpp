// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_0044987A.cpp
// Functions: 0x0044987a to 0x00449f5f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tHelmOfficerSystem.h"

// HYPOTHESIS: the return type; the original only clears eax after deleting the object.
// FUNCTION: STARFLEETOP 0x0044987a
int tShipSystemsExt::vfunction1()
{
    static tObject_0040ce21 marker("Eeeekkk!");
    delete this;
    return 0;
}

// FUNCTION: STARFLEETOP 0x004498bc
void tShipSystemsExt::vfunction25( char* param_1 )
{
    if ( param_1[6] == 1 )
    {
        fn_0044a833();
        m941 = true;
    }
    else
    {
        m941 = false;
    }
}

// HYPOTHESIS: the network message that sets a mode of the ship; its class is not known.
struct tObject_004498e2_msg
{
    int field_0;
    int field_4;    // the mode
    char field_8;   // on or off
};

// FUNCTION: STARFLEETOP 0x004498e2
void tShipSystemsExt::vfunction24( tObject_004498e2_msg* msg )
{
    static tObject_0040ce21 marker("Mode NOT Mood!");

    if ( msg )
    {
        switch ( msg->field_4 )
        {
        case 10:
            if ( m6ac )
            {
                tHelmOfficerSystem* helm = (tHelmOfficerSystem*)vfunction80();
                if ( helm && msg->field_8 )
                {
                    helm->fn_0043c5ca();
                    ((tEntityShip*)m6ac)->field_940 = 30.0f;
                }
            }
            break;
        case 8:
            if ( m6ac )
            {
                tEngineeringOfficerSystem* engineer = (tEngineeringOfficerSystem*)vfunction77();
                if ( engineer )
                {
                    if ( msg->field_8 )
                        engineer->fn_0043b7ba();
                    else
                        engineer->fn_0043b7d1();
                }
            }
            break;
        case 6:
            if ( m6ac )
            {
                tHelmOfficerSystem* helm = (tHelmOfficerSystem*)vfunction80();
                if ( helm )
                {
                    if ( msg->field_8 )
                        helm->fn_0043bfd7();
                    else
                        helm->fn_0043bff8();
                }
            }
            break;
        case 0:
            if ( m6ac )
                ((tEntityShip*)m6ac)->fn_00419d71( msg->field_8 );
            break;
        }
    }
}

// FUNCTION: STARFLEETOP 0x00449bfd
void tShipSystemsExt::fn_00449bfd( tSFCStream& buf, int param_2 )
{
    int flags = 2;
    if ( ( param_2 & 4U ) > 0 )
    {
        flags = 6;
    }
    int id = 1;
    fn_0040d924( &id, buf );
    vfunction11( (int)&buf, param_2, flags );
}

// FUNCTION: STARFLEETOP 0x00449c3a
void tShipSystemsExt::fn_00449c3a( tSFCStream& buf, int param_2 )
{
    int flags = 1;
    if ( ( param_2 & 4U ) > 0 )
    {
        flags = 5;
    }
    vfunction11( (int)&buf, param_2, flags );
}
