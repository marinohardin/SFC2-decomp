// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_0044987A.cpp
// Functions: 0x0044987a to 0x00449f5f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tObject_0040ce21.h"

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
