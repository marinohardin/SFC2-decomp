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

void fn_006c9f40();

// HYPOTHESIS: the one stack argument the original pops is unused; its type is not known.
// FUNCTION: STARFLEETOP 0x005da4fa
void __stdcall fn_005da4fa(int)
{
    fn_006c9f40();
}

// HYPOTHESIS: the object 0x005da4a8 is called on; the table gives no class for it. The five
// stack arguments are passed through unchanged and their types are not known.
class fn_005da4a8_Object
{
public:
    void fn_005da4a8(int, int, int, int, int);
};

// FUNCTION: STARFLEETOP 0x005da502
void fn_005da502(int a, int b, int c, int d, int e, fn_005da4a8_Object* object)
{
    object->fn_005da4a8(a, b, c, d, e);
}
