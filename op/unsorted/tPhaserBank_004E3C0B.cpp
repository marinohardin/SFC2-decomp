#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPhaserBank.h"

// HYPOTHESIS: the five tables below hold one value per row and range bracket: first the upper
// bounds of the brackets, then the six rows. Nothing names them or the functions.
extern const float dc_g_phaser1Ranges[11];	// 0x00856a40
extern const unsigned char dc_g_phaser1Damage[6][11];	// 0x008569fc
extern const float dc_g_phaser2Ranges[8];	// 0x00856a9c
extern const unsigned char dc_g_phaser2Damage[6][8];	// 0x00856a6c
extern const float dc_g_phaser3Ranges[6];	// 0x00856ae0
extern const unsigned char dc_g_phaser3Damage[6][6];	// 0x00856abc
extern const float dc_g_phaser4Ranges[13];	// 0x00856b48
extern const unsigned char dc_g_phaser4Damage[6][13];	// 0x00856af8
extern const float dc_g_phaserG2Ranges[8];	// 0x00856bac
extern const unsigned char dc_g_phaserG2Damage[6][8];	// 0x00856b7c

// Members that do not use this: 0x004e3598 loads the bank into ecx for each call.
// FUNCTION: STARFLEETOP 0x004e3c0b
int tPhaserBank::dc_GetPhaser1Damage(int row, int range)	// the caller logs "Phaser1"
{
    float distance = range;
    int bracket = 0;
    while (distance >= dc_g_phaser1Ranges[bracket])
    {
        if (++bracket >= 11)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++bracket >= 11)
            return 0;
    }
    return dc_g_phaser1Damage[row - 1][bracket];
}

// FUNCTION: STARFLEETOP 0x004e3c5c
int tPhaserBank::dc_GetPhaser2Damage(int row, int range)	// the caller logs "Phaser2"
{
    float distance = range;
    int bracket = 0;
    while (distance >= dc_g_phaser2Ranges[bracket])
    {
        if (++bracket >= 8)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++bracket >= 8)
            return 0;
    }
    return dc_g_phaser2Damage[row - 1][bracket];
}

// FUNCTION: STARFLEETOP 0x004e3caa
int tPhaserBank::dc_GetPhaser3Damage(int row, int range)	// the caller logs "Phaser3"; the first phaser G (type 12) uses it too
{
    float distance = range;
    int bracket = 0;
    while (distance >= dc_g_phaser3Ranges[bracket])
    {
        if (++bracket >= 6)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++bracket >= 6)
            return 0;
    }
    return dc_g_phaser3Damage[row - 1][bracket];
}

// FUNCTION: STARFLEETOP 0x004e3cfb
int tPhaserBank::dc_GetPhaser4Damage(int row, int range)	// the caller logs "Phaser4"
{
    float distance = range;
    int bracket = 0;
    while (distance >= dc_g_phaser4Ranges[bracket])
    {
        if (++bracket >= 13)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++bracket >= 13)
            return 0;
    }
    return dc_g_phaser4Damage[row - 1][bracket];
}

// FUNCTION: STARFLEETOP 0x004e3d4c
int tPhaserBank::dc_GetPhaserG2Damage(int row, int range)	// for weapon type 13, which tPhG2_Creator makes
{
    float distance = range;
    int bracket = 0;
    while (distance >= dc_g_phaserG2Ranges[bracket])
    {
        if (++bracket >= 8)
            return 0;
    }
    while (row > 6)
    {
        row--;
        if (++bracket >= 8)
            return 0;
    }
    return dc_g_phaserG2Damage[row - 1][bracket];
}

// FUNCTION: STARFLEETOP 0x004e3d9a
bool tPhaserBank::dc_IsPhaserG()	// the types logged as "PhaserG"
{
    if (fWeaponType == 0xc || fWeaponType == 0xd)
        return true;
    return false;
}

// FUNCTION: STARFLEETOP 0x004e3dd0
// FUNCTION: STARFLEETOP 0x004e3dc4
// FUNCTION: STARFLEETOP 0x004e3dba
tHeavyPhaser_Creator g_HeavyPhaser_Creator;
