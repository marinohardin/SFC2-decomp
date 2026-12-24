//	fn_004D6E73.cpp: functions from 0x004d6e73 to 0x004d6fef (original file unknown).
// Evidence:  marker (an object start the exe shows)

#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_004d703f_Array.h"

// HYPOTHESIS: one 16-byte record of the table; a new one has three zeros after its value.
struct fn_004d6f22_Record
{
    fn_004d6f22_Record() : m04(0.0f), m08(0.0f), m0c(0.0f) {}

    float m00;
    float m04;
    float m08;
    float m0c;
};

// FUNCTION: STARFLEETOP 0x004d6f22
void fn_004e2895_field148_type::fn_004d6f22(const void* table, unsigned char count)
{
    if (field_00 + count < 50) {
        for (int i = 0; i < count; i++) {
            fn_004d6f22_Record record;
            record.m00 = ((const float*)table)[i];
            *(fn_004d6f22_Record*)field_04[field_00] = record;
            field_00++;
        }
        ((fn_004d703f_Array*)this)->fn_004d703f();
    }
}

// HYPOTHESIS: the object holds a bank count in its first byte and 16-byte records from
// offset 4; the value goes to offset 8 of a record.
// FUNCTION: STARFLEETOP 0x004d6fb5
bool fn_004d77ec_type::fn_004d6fb5(unsigned char param_1, float param_2)
{
    if (param_1 < *(unsigned char*)this) {
        *(float*)((char*)this + param_1 * 16 + 0xc) = param_2;
        return true;
    }
    return false;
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
