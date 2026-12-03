// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: the table's first byte is its bank count; 0x004d77ec loops up to it. The class
// declares no members yet, so the byte is read through this.
// FUNCTION: STARFLEETOP 0x005da49d
unsigned char fn_004d77ec_type::fn_005da49d()
{
    return *(unsigned char*)this;
}
