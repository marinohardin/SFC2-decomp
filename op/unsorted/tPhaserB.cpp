//	tPhaserB.cpp: tPhaserB's members from 0x004e4c0f to 0x004e4fda (original file unknown).
// Evidence:  class (functions of this class outside every evidenced unit)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tPhaserB.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: a global tMatrix at 0x0092efc0; its name is not known.
// FUNCTION: STARFLEETOP 0x004e4bec
// FUNCTION: STARFLEETOP 0x004e4bfd
tMatrix g_0092efc0;

// FUNCTION: STARFLEETOP 0x004e4c0f
tPhaserB::tPhaserB(int param_1, fn_004e1e99_arg* param_2)
    : tBaseWeapon(param_1)
{
    static fn_0040ce21_type marker("You talkin' to me?");
    fWeaponType = param_2->field_00;
    field_100 = param_2->field_04;
    field_104 = param_2->field_08;
    field_108 = param_2->field_0c;
    vfunction65(0);
    vfunction124(0);
    field_18 = fn_00453c60("PhaserB", 39067, 0);
    vfunction148();
    field_38 = 4.0f;
    field_110 = 9;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e4cd1 _$E8

// FUNCTION: STARFLEETOP 0x004e4cd2
unsigned tPhaserB::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    static fn_0040ce21_type marker("tPhaserB::mStreamOutSystemSpecificData");

    return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e4d16 _$E10

// HYPOTHESIS: the per-type table passed with its entry count, of the same kind as
// tPhaserBank's tables.
extern const float g_00856eb4[];

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// FUNCTION: STARFLEETOP 0x004e4d17
void tPhaserB::vfunction148()
{
    // MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
    ((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
    // MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
    fn_004d6fd4((fn_004d77ec_type*)&field_148);
    field_148.fn_004d6f22(g_00856eb4, 9);
}

extern tEntityMgr g_008e1060;

// tPhaserA's vftable holds the same address.
// FUNCTION: STARFLEETOP 0x004e4d3c
int tPhaserB::vfunction133()
{
    field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
    if (field_f4 < 410.0f)
        return 0;
    return 1;
}

// HYPOTHESIS: tPhaserB's own constants for the two floats, as tPhaserA's 0x004e4680 reads.
extern const float g_007a8538;
extern const float g_007a853c;

// FUNCTION: STARFLEETOP 0x004e4d76
void tPhaserB::vfunction65(char param_1)
{
    field_fc = param_1;
    field_38 = g_007a8538;
    fMainWeaponPowerRequest = g_007a853c;
    vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004e4da4
void tPhaserB::vfunction124(int param_1)
{
    fHolding = param_1;
    float rest = (4 - param_1) * fMainWeaponPowerRequest;
    // HYPOTHESIS: slot 71 takes a float, as tIndividualShipSystem declares it; tBaseWeapon.h
    // has it as an int.
    ((tIndividualShipSystem *)this)->vfunction71(param_1 * g_007a853c);
    field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004e4dea
float tPhaserB::vfunction143(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: param_2 (ret 8) is unused, as in tPhaserA's override.
    if (param_1 == -1 || (param_1 >= fHolding && param_1 < vfunction106()))
        return 2.0f;
    return 0.0f;
}

// HYPOTHESIS: a constant of this function's own; it holds 2.0 at an address apart from the one
// vfunction143 reads.
extern const float g_007a8540;

// FUNCTION: STARFLEETOP 0x004e4e1d
float tPhaserB::vfunction142(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: param_2 (ret 8) is unused, as in vfunction143.
    if (param_1 == -1 || (param_1 < fHolding && param_1 < vfunction106()))
        return g_007a8540;
    return 0.0f;
}

// HYPOTHESIS: a per-row byte table, as tPhaserA's 0x004e48cc reads; name not known.
extern const unsigned char g_00856e7c[];

// The frame-time scale, as tPhaserB's 0x004e5022 declares it.
extern double g_00799f68;

extern tEntityMgr g_008e1060;

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916, as in
// tPhaserXBank's 0x004e5958.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot: a roll from the global's count, adjusted by the
// conditions below, picks the row of the byte table and the range picks the column.
// FUNCTION: STARFLEETOP 0x004e4e50
int tPhaserB::fn_004e4e50()
{
    fn_0090be9c_type* source = g_0090be9c;
    int roll = (int)(source->vfunction7() * g_00799f68 / source->field_20);
    float range = ((fn_004e20f4_field2c_type*)field_2c)->vfunction108(field_f4, 0);
    int step = ((fn_004e20f4_field2c_type*)field_2c)->vfunction110(0) + 1 + roll;
    fn_004e5958_slot78_type* slot78 = ((fn_004e20f4_field2c_type*)field_2c)->vfunction78();
    if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
        step--;
    if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
        step--;
    int column = 0;
    while (range >= g_00856eb4[column])
    {
        column++;
        if (column >= 9)
            return 0;
    }
    if (step > 6)
        return 0;
    int damage = g_00856e7c[(step - 1) * 9 + column];
    if (g_0092eabd)
    {
        fn_004e2b02_ship_type* ship = (fn_004e2b02_ship_type*)vfunction33();
        int shipID = -1;
        if (ship != 0)
            shipID = ship->field_1c;
        // MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
        fn_004d8916(shipID, fTarget, field_f4, damage, (int)"PhaserB");
    }
    // HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
    fn_004e2b02_ship_type* target = (fn_004e2b02_ship_type*)g_008e1060.fn_0042496f(fTarget);
    if (target != 0 && target->vfunction32())
        damage = vfunction101(damage, fTarget);
    return damage;
}

// 1/6, as the other weapons' units declare it.
extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004e4fc2
float tPhaserB::vfunction118(unsigned char param_1)
{
    return g_00856e7c[param_1];
}

// FUNCTION: STARFLEETOP 0x004e4fda
float tPhaserB::vfunction114(unsigned char param_1, int param_2, int param_3)
{
    // HYPOTHESIS: param_2 is unused, as in tPhaserBank's override.
    if (param_1 >= 9)
        return 0.0f;
    float total = 0.0f;
    for (int i = param_3; i < 6; i++)
        total += g_00856e7c[i * 9 + param_1];
    return total * g_0079bc20;
}
