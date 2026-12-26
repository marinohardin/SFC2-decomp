// Unit:      unsorted/tInterpreter.cpp
// Functions: 0x00680210 to 0x00680210, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tInterpreter.h"

extern short g_00882e16;

// FUNCTION: STARFLEETOP 0x00680210
tInterpreter::tInterpreter( c_tInterpreter_Owner *owner, int a, unsigned char *code )
{
    field_FE4 = 1;
    field_0C = a;
    field_FC8 = owner;
    if ( owner )
        field_10 = owner->fn_0067d930();
    else
        field_10 = (unsigned short)g_00882e16;
    field_FE8 = 0;
    field_08 = code;
}
