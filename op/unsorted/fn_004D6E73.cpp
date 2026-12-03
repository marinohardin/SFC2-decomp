//	fn_004D6E73.cpp: functions from 0x004d6e73 to 0x004d6fef (original file unknown).
// Evidence:  marker (an object start the exe shows)

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: the object holds a bank count in its first byte and 16-byte records from
// offset 4; the value goes to offset 8 of a record.
// HYPOTHESIS: the original returns bool (al = 1 when the index is in range, else 0);
// tBaseWeapon.h still declares this member void.
// FUNCTION: STARFLEETOP 0x004d6fb5
void fn_004d77ec_type::fn_004d6fb5(unsigned char param_1, float param_2)
{
    if (param_1 < *(unsigned char*)this) {
        *(float*)((char*)this + param_1 * 16 + 0xc) = param_2;
    }
}

// HYPOTHESIS: a member of the same table (the original takes it in ecx); it clears offset 4
// of every record.
// MATCH-ONLY: __fastcall free function, because the class's header does not declare the member.
// FUNCTION: STARFLEETOP 0x004d6fd4
void __fastcall fn_004d6fd4(fn_004d77ec_type* table)
{
    for (int i = 0; i < *(unsigned char*)table; i++) {
        *(float*)((char*)table + i * 16 + 8) = 0.0f;
    }
}
