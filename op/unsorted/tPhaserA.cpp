//	tPhaserA.cpp: tPhaserA's members from 0x004e4552 to 0x004e48e4 (original file unknown).
// Evidence:  class (functions of this class outside every evidenced unit)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tPhaserA.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the per-type table passed with its entry count, of the same kind as
// tPhaserBank's tables.
extern const float g_00856dd0[];

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// HYPOTHESIS: two constants at fixed addresses, 4.0 and 2.0 by the analysis; names not known.
extern const float g_007a82b8;
extern const float g_007a82bc;

int fn_00453c60(const char* param_1, int param_2, int param_3);

// HYPOTHESIS: a global tMatrix at 0x0092ef68; its name is not known.
// FUNCTION: STARFLEETOP 0x004e452f
// FUNCTION: STARFLEETOP 0x004e4540
tMatrix g_0092ef68;

// FUNCTION: STARFLEETOP 0x004e4552
tPhaserA::tPhaserA(int param_1, fn_004e1e99_arg* param_2)
    : tBaseWeapon(param_1)
{
    static fn_0040ce21_type marker("badda bing badda bang");
    fWeaponType = param_2->field_00;
    field_100 = param_2->field_04;
    field_104 = param_2->field_08;
    field_108 = param_2->field_0c;
    vfunction65(0);
    vfunction124(0);
    field_18 = fn_00453c60("PhaserA", 39067, 0);
    vfunction148();
    field_38 = g_007a82b8;
    field_110 = 13;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e4615 _$E8

// FUNCTION: STARFLEETOP 0x004e4616
unsigned tPhaserA::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    static fn_0040ce21_type marker("tPhaserA::mStreamOutSystemSpecificData");
    return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e465a _$E10

// FUNCTION: STARFLEETOP 0x004e465b
void tPhaserA::vfunction148()
{
    // MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
    ((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
    // MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
    fn_004d6fd4((fn_004d77ec_type*)&field_148);
    field_148.fn_004d6f22(g_00856dd0, 9);
}

// FUNCTION: STARFLEETOP 0x004e4680
void tPhaserA::vfunction65(char param_1)
{
    field_fc = param_1;
    field_38 = g_007a82b8;
    fMainWeaponPowerRequest = g_007a82bc;
    vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004e46ae
void tPhaserA::vfunction124(int param_1)
{
    fHolding = param_1;
    float value = (4 - param_1) * fMainWeaponPowerRequest;
    vfunction71(param_1 * g_007a82bc);
    field_34 = value;
}

// FUNCTION: STARFLEETOP 0x004e46f4
float tPhaserA::vfunction143(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: param_2 (ret 8) is unused, as in tPhaserBank's override.
    if (param_1 == -1 || (param_1 >= fHolding && param_1 < vfunction106()))
        return 2.0f;
    return 0.0f;
}

// HYPOTHESIS: a third constant after the two above, 2.0 by its use; name not known.
extern const float g_007a82c0;

// FUNCTION: STARFLEETOP 0x004e4727
float tPhaserA::vfunction142(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: param_2 (ret 8) is unused, as in vfunction143.
    if (param_1 == -1 || (param_1 < fHolding && param_1 < vfunction106()))
        return g_007a82c0;
    return 0.0f;
}

// HYPOTHESIS: the damage table, one row of nine range brackets for each die step from 1 to 6;
// name not known.
extern const unsigned char g_00856d98[];

// HYPOTHESIS: the double scale 0x004e492c also applies to the global's count.
extern double g_00799f68;

// HYPOTHESIS: the flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// FUNCTION: STARFLEETOP 0x004e475a
int tPhaserA::fn_004e475a()
{
    // HYPOTHESIS: rolls the damage of one shot, as tPhaserXBank's 0x004e5958 does: a die step from
    // the global's count and total, adjusted by the conditions below, picks the table's row and
    // the range its column.
    fn_0090be9c_type* source = g_0090be9c;
    int roll = (int)((double)source->vfunction7() * g_00799f68 / (double)source->field_20);
    float range = ((fn_004e20f4_field2c_type*)field_2c)->vfunction108(field_f4, 0);
    int step = roll + 1 + ((fn_004e20f4_field2c_type*)field_2c)->vfunction110(0);
    fn_004e5958_slot78_type* slot78 = ((fn_004e20f4_field2c_type*)field_2c)->vfunction78();
    if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
        step--;
    if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
        step--;
    int bracket = 0;
    while (range >= g_00856dd0[bracket])
    {
        bracket++;
        if (bracket >= 9)
            return 0;
    }
    if (step > 6)
        return 0;
    int damage = g_00856d98[(step - 1) * 9 + bracket];
    if (g_0092eabd)
    {
        fn_004e2b02_ship_type* ship = (fn_004e2b02_ship_type*)vfunction33();
        int shipID = -1;
        if (ship != 0)
            shipID = ship->field_1c;
        // HYPOTHESIS: the last parameter is the weapon's name, which 0x004d8916 prints with %s; its
        // unit declares it as an int.
        fn_004d8916(shipID, fTarget, field_f4, damage, (int)"PhaserA");
    }
    fn_004e2b02_ship_type* target = (fn_004e2b02_ship_type*)g_008e1060.fn_0042496f(fTarget);
    if (target != 0 && target->vfunction32())
        damage = vfunction101(damage, fTarget);
    return damage;
}

// FUNCTION: STARFLEETOP 0x004e48cc
float tPhaserA::vfunction118(unsigned char param_1)
{
    return g_00856d98[param_1];
}

// 1/6, as the other weapons' units declare it.
extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004e48e4
float tPhaserA::vfunction114(unsigned char param_1, int param_2, int param_3)
{
    // HYPOTHESIS: param_2 is unused, as in tPhaserB's override.
    if (param_1 >= 9)
        return 0.0f;
    float total = 0.0f;
    for (int i = param_3; i < 6; i++)
        total += g_00856d98[i * 9 + param_1];
    return total * g_0079bc20;
}
