// Unit:      unsorted/fn_00444000.cpp
// Functions: 0x004447ce to 0x004449dc, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"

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
