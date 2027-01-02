//	fn_004D6E73.cpp: functions from 0x004d6e73 to 0x004d6fef (original file unknown).
// Evidence:  marker (an object start the exe shows)

// MATCH-ONLY: fn_004e2895_field148_type.h declares 0x004d6eec and 0x004d6fef for this unit only.
#define FN_004E2895_TABLE_COPIES 1

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_004d703f_Array.h"
#include "unsorted/fn_004d6eb6_Base.h"
#include <string.h>
// MATCH-ONLY: the original clears the four words with string stores, not a call.
#pragma intrinsic(memset)

// HYPOTHESIS: one 16-byte record of the table; a new one has three zeros after its value.
struct fn_004d6f22_Record
{
    fn_004d6f22_Record() : m04(0.0f), m08(0.0f), m0c(0.0f) {}
    // HYPOTHESIS: the constructor at 0x004d6ec7 walks the table as these records.

    float m00;
    float m04;
    float m08;
    float m0c;
};

// HYPOTHESIS: a global tMatrix at 0x0092ea78; its name is not known.
// FUNCTION: STARFLEETOP 0x004d6e67
// FUNCTION: STARFLEETOP 0x004d6ea4
tMatrix g_0092ea78;

// HYPOTHESIS: the original forms the words' address before it zeroes eax; here the two are the
// other way round.
// FUNCTION: STARFLEETOP 0x004d6eb6
fn_004d6eb6_Base::fn_004d6eb6_Base()
{
    field_00 = 0;
    memset(field_04, 0, sizeof(field_04));
}

// FUNCTION: STARFLEETOP 0x004d6ec7
fn_004e2895_field148_type::fn_004e2895_field148_type()
{
    field_00 = 0;
    fn_004d6f22_Record* record = (fn_004d6f22_Record*)field_04;
    for (int i = 0; i < 50; i++, record++) {
        record->m00 = 0.0f;
        record->m04 = 0.0f;
        record->m08 = 0.0f;
        record->m0c = 0.0f;
    }
}

// FUNCTION: STARFLEETOP 0x004d6eec
fn_004e2895_field148_type& fn_004e2895_field148_type::fn_004d6eec(const fn_004e2895_field148_type& other)
{
    if (this == &other) {
        return *this;
    }
    field_00 = other.field_00;
    for (int i = 0; i < field_00; i++) {
        *(fn_004d6f22_Record*)field_04[i] = *(const fn_004d6f22_Record*)other.field_04[i];
    }
    return *this;
}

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
// offset 4; the three setters write offsets 4, 12 and 8 of a record.
// FUNCTION: STARFLEETOP 0x004d6f77
bool fn_004d77ec_type::fn_004d6f77(unsigned char param_1, float param_2)
{
    if (param_1 < *(unsigned char*)this) {
        *(float*)((char*)this + param_1 * 16 + 8) = param_2;
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x004d6f96
bool fn_004d77ec_type::fn_004d6f96(unsigned char param_1, float param_2)
{
    if (param_1 < *(unsigned char*)this) {
        *(float*)((char*)this + param_1 * 16 + 0x10) = param_2;
        return true;
    }
    return false;
}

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

// FUNCTION: STARFLEETOP 0x004d6fef
void fn_004e2895_field148_type::fn_004d6fef(const fn_004e2895_field148_type& other)
{
    if (field_00 + other.field_00 < 50) {
        for (int i = 0; i < other.field_00; i++) {
            *(fn_004d6f22_Record*)field_04[field_00] = *(const fn_004d6f22_Record*)other.field_04[i];
            field_00++;
        }
        ((fn_004d703f_Array*)this)->fn_004d703f();
        ::fn_004d6fd4((fn_004d77ec_type*)this);
    }
}
