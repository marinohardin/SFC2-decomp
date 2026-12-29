#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// HYPOTHESIS: the five tables below hold one value per row and range bracket: first the upper
// bounds of the brackets, then the six rows. Nothing names them or the functions.
extern const float g_00856a40[11];
extern const unsigned char g_008569fc[6][11];
extern const float g_00856a9c[8];
extern const unsigned char g_00856a6c[6][8];
extern const float g_00856ae0[6];
extern const unsigned char g_00856abc[6][6];
extern const float g_00856b48[13];
extern const unsigned char g_00856af8[6][13];
extern const float g_00856bac[8];
extern const unsigned char g_00856b7c[6][8];

// Members that do not use this: 0x004e3598 loads the bank into ecx for each call.
// FUNCTION: STARFLEETOP 0x004e3c0b
int tPhaserBank::fn_004e3c0b(int row, int range)
{
    float distance = range;
    int i = 0;
    while (distance >= g_00856a40[i])
    {
        if (++i >= 11)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++i >= 11)
            return 0;
    }
    return g_008569fc[row - 1][i];
}

// FUNCTION: STARFLEETOP 0x004e3c5c
int tPhaserBank::fn_004e3c5c(int row, int range)
{
    float distance = range;
    int i = 0;
    while (distance >= g_00856a9c[i])
    {
        if (++i >= 8)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++i >= 8)
            return 0;
    }
    return g_00856a6c[row - 1][i];
}

// FUNCTION: STARFLEETOP 0x004e3caa
int tPhaserBank::fn_004e3caa(int row, int range)
{
    float distance = range;
    int i = 0;
    while (distance >= g_00856ae0[i])
    {
        if (++i >= 6)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++i >= 6)
            return 0;
    }
    return g_00856abc[row - 1][i];
}

// FUNCTION: STARFLEETOP 0x004e3cfb
int tPhaserBank::fn_004e3cfb(int row, int range)
{
    float distance = range;
    int i = 0;
    while (distance >= g_00856b48[i])
    {
        if (++i >= 13)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++i >= 13)
            return 0;
    }
    return g_00856af8[row - 1][i];
}

// FUNCTION: STARFLEETOP 0x004e3d4c
int tPhaserBank::fn_004e3d4c(int row, int range)
{
    float distance = range;
    int i = 0;
    while (distance >= g_00856bac[i])
    {
        if (++i >= 8)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++i >= 8)
            return 0;
    }
    return g_00856b7c[row - 1][i];
}

// FUNCTION: STARFLEETOP 0x004e3d9a
bool tPhaserBank::fn_004e3d9a()
{
    if (fWeaponType == 0xc || fWeaponType == 0xd)
        return true;
    return false;
}

// FUNCTION: STARFLEETOP 0x004e3dc4
// FUNCTION: STARFLEETOP 0x004e3dba
tHeavyPhaser_Creator g_HeavyPhaser_Creator;
