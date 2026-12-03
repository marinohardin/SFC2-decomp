// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: the table's first byte is its bank count; 0x004d77ec loops up to it. The class
// declares no members yet, so the byte is read through this.
// FUNCTION: STARFLEETOP 0x005da49d
unsigned char fn_004d77ec_type::fn_005da49d()
{
    return *(unsigned char*)this;
}

// HYPOTHESIS: probably a getter of the same table as 0x005da49d; only the byte at offset 2 is
// known, and no class evidence ties it there.
// FUNCTION: STARFLEETOP 0x005da4a4
unsigned char __fastcall fn_005da4a4(unsigned char* param_1)
{
    return param_1[2];
}
