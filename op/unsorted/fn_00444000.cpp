// Unit:      unsorted/fn_00444000.cpp
// Functions: 0x004447ce to 0x004449dc, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern float g_0090bee0;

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
        ((tMinMaxFloat*)&m44.pad42c[0x434 - 0x42c])->vfunction3( 0.0f );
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
