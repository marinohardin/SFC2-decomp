#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2895_field148_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tPhaserBank.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the stream archive helpers of the SDK's sfcstreams, called as
// (value, stream, mode, field name); which sibling each address is has not been confirmed.
void fn_0040e9df(int &aValue, tSFCStream &s, unsigned mode, const char *aText);
void fn_0040eafc(bool &aValue, tSFCStream &s, unsigned mode, const char *aText);
void fn_0040eb35(float &aValue, tSFCStream &s, unsigned mode, const char *aText);

// HYPOTHESIS: looks a name up and returns an id, as tCloakSystem calls it with "Cloak".
int __cdecl fn_00453c60(const char* name, int a2, int a3);

// HYPOTHESIS: the same global object as tCloakSystem uses at 0x0090be60 (see
// game/Source/entity/entity_physical.cpp); it belongs in a shared header once one exists.
// Only the members 0x004e2b02 uses are declared here.

#include "unsorted/tObject_0090be60.h"
#include "unsorted/tIndividualShipSystem.h"




extern tObject_0090be60 *gObject_0090be60;

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

#include "unsorted/fn_0090bed8_type.h"

// HYPOTHESIS: float constants in the original's read-only data.
extern float g_007959c8;
extern float g_007977c0;
// HYPOTHESIS: a float constant read by 0x004e245e, a margin below the maximum.
extern float g_007a166c;
// HYPOTHESIS: a float constant returned by 0x004e24b0 when the rate is zero.
extern float g_0079d508;

// HYPOTHESIS: a float global at 0x007a7fa8, the initial value of the first per-arc array.
extern float g_007a7fa8;

// HYPOTHESIS: float globals read by 0x004e2243, one per phaser type.
extern float g_007a7fac;
extern float g_007a7fb0;
extern float g_007a7fb4;
extern float g_007a7fb8;
extern float g_007a7fbc;

// HYPOTHESIS: byte tables in the original's data, one row of per-range values for each of
// six columns, read by 0x004e25c0 for each phaser type; 0x00856abc serves two types.
extern unsigned char dc_g_phaser1Damage[6][11];	// 0x008569fc
extern unsigned char dc_g_phaser2Damage[6][8];	// 0x00856a6c
extern unsigned char dc_g_phaser3Damage[6][6];	// 0x00856abc
extern unsigned char dc_g_phaser4Damage[6][13];	// 0x00856af8
extern unsigned char dc_g_phaserG2Damage[6][8];	// 0x00856b7c
// HYPOTHESIS: a float constant 0x004e25c0 scales its sum by.
extern float g_0079bc20;
// HYPOTHESIS: a float constant 0x004e28fc compares each recovery timer with; below it a
// bank is ready to fire.

// HYPOTHESIS: per-type tables in the original's data, passed with their entry count; read
// as floats, since 0x004e2aaa loads their first entries with fld.
extern const float dc_g_phaser1Ranges[];	// 0x00856a40
extern const float dc_g_phaser2Ranges[];	// 0x00856a9c
extern const float dc_g_phaser3Ranges[];	// 0x00856ae0
extern const float dc_g_phaser4Ranges[];	// 0x00856b48
extern const float dc_g_phaserG2Ranges[];	// 0x00856bac

// HYPOTHESIS: a global matrix at 0x0092ef10; its name is not known.
// FUNCTION: STARFLEETOP 0x004e1e6c
// FUNCTION: STARFLEETOP 0x004e1e7d
tMatrix g_0092ef10;

// FUNCTION: STARFLEETOP 0x004e1e8f
tPhaserBank::tPhaserBank(int param_1, fn_004e1e99_arg* param_2)
    : tBaseWeapon(param_1)
{
    static fn_0040ce21_type marker("I want my money from!");
    fWeaponType = param_2->field_00;
    field_100 = param_2->field_04;
    field_104 = param_2->field_08;
    field_108 = param_2->field_0c;
    for (int i = 0; i < 4; i++)
    {
        field_470[i] = g_007a7fa8;
        field_480[i] = 0.0f;
    }
    field_4c8 = 0;
    field_4c0 = false;
    field_4cc = false;
    fn_004e20f4();
    field_4d8 = false;
    field_4d0 = 0.0;
    fn_004e2895();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e1f60 _$E8

// FUNCTION: STARFLEETOP 0x004e1f61
unsigned tPhaserBank::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    static fn_0040ce21_type marker("tPhaserBank::mStreamOutSystemSpecificData");
    unsigned result;
    int i;

    result = tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
    // HYPOTHESIS: the two identical blocks are the original's two cases, written out twice.
    if ((result & 8) > 0)
    {
        result = vfunction24((int)&s, result, mode);
        fn_0040e9df(field_4c4, s, mode, "fNumberofBanks");
        fn_0040e9df(field_4c8, s, mode, "fCurrentBank");
        fn_0040eafc(field_4c0, s, mode, "fBankUsedthisTimeSlice");
        for (i = 0; i < field_4c4; i++)
            fn_0040eb35(field_470[i], s, mode, "fRecoverTimer[i]");
    }
    else if ((result & 0x20) <= 0 && (result & 0x80) > 0)
    {
        result = vfunction24((int)&s, result, mode);
        fn_0040e9df(field_4c4, s, mode, "fNumberofBanks");
        fn_0040e9df(field_4c8, s, mode, "fCurrentBank");
        fn_0040eafc(field_4c0, s, mode, "fBankUsedthisTimeSlice");
        for (i = 0; i < field_4c4; i++)
            fn_0040eb35(field_470[i], s, mode, "fRecoverTimer[i]");
    }
    return result;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e20d0 _$E10

// FUNCTION: STARFLEETOP 0x004e20f4
void tPhaserBank::fn_004e20f4()
{
    float a = 0.0f;
    float b = 0.0f;

    // HYPOTHESIS: fWeaponType is the phaser type; the names and numbers are per-type settings.
    // The name strings are the exe's own: "Phaser1" at 0x00856c30, "Phaser2" 0x00856c38,
    // "Phaser3" 0x00856c40, "Phaser4" 0x00856c48, "PhaserG" 0x00856c50. Cases 12 and 13 are
    // written separately because the compiler's linear compare chain needs six targets; the
    // two identical bodies are merged into one in the output.
    switch (fWeaponType)
    {
    case 8:
        a = 1.0f;
        b = 1.0f;
        vfunction65(0);
        fn_004e20d1("Phaser1", 0x8480);
        break;
    case 9:
        a = 1.0f;
        b = 1.0f;
        vfunction65(0);
        fn_004e20d1("Phaser2", 0x537a);
        break;
    case 10:
        b = a = g_007959c8;
        vfunction65(12);
        fn_004e20d1("Phaser3", 10000);
        break;
    case 11:
        b = a = g_007977c0;
        vfunction65(0);
        fn_004e20d1("Phaser4", 0x1fe28);
        break;
    case 12:
        a = 1.0f;
        b = 1.0f;
        vfunction65(12);
        fn_004e20d1("PhaserG", 40000);
        break;
    case 13:
        a = 1.0f;
        b = 1.0f;
        vfunction65(12);
        fn_004e20d1("PhaserG", 40000);
        break;
    default:
        break;
    }
    field_4c4 = field_104 + 1;
    vfunction57(field_4c4 * 128);
    vfunction55(field_4c4 * 128);
    vfunction67(a);
    vfunction69(field_4c4 * b);
    ((fn_004e20f4_field2c_type*)field_2c)->vfunction118();
}

// FUNCTION: STARFLEETOP 0x004e2243
float tPhaserBank::fn_004e2243(int i)
{
    // HYPOTHESIS: the time left before bank i recovers, per phaser type.
    switch (fWeaponType)
    {
    case 8:
        return g_007a7fa8 - field_470[i];
    case 9:
        return g_007a7fac - field_470[i];
    case 10:
        return (g_007a7fb0 - field_470[i]) * g_007959c8;
    case 11:
        return (g_007a7fbc - field_470[i]) * 2.0f;
    case 12:
        // HYPOTHESIS: cases 12 and 13 read every fourth float of the array at 0x480.
        return g_007a7fb4 - field_480[i * 4];
    case 13:
        return g_007a7fb8 - field_480[i * 4];
    default:
        return 0.0f;
    }
}

// FUNCTION: STARFLEETOP 0x004e22d5
float tPhaserBank::vfunction79()
{
    // HYPOTHESIS: the recovery time left for the first bank.
    return fn_004e2243(0);
}

// FUNCTION: STARFLEETOP 0x004e22dd
float tPhaserBank::vfunction109()
{
    // HYPOTHESIS: the recovery time left for the second bank; returns a float like vfunction79.
    return fn_004e2243(1);
}

// FUNCTION: STARFLEETOP 0x004e22e5
float tPhaserBank::vfunction110()
{
    // HYPOTHESIS: the recovery time left for the third bank; returns a float like vfunction79.
    return fn_004e2243(2);
}

// FUNCTION: STARFLEETOP 0x004e22ed
float tPhaserBank::vfunction111()
{
    // HYPOTHESIS: the recovery time left for the fourth bank; returns a float like vfunction79.
    return fn_004e2243(3);
}

// FUNCTION: STARFLEETOP 0x004e22f5
void tPhaserBank::vfunction105(int param_1)
{
    tBaseWeapon::vfunction105(param_1);
    fn_004e20f4();
}

// FUNCTION: STARFLEETOP 0x004e230c
void tPhaserBank::vfunction102()
{
    // HYPOTHESIS: resets the recovery timer of every bank from the first one (slot 106) to
    // the bank count (slot 11) to the full time for the phaser type.
    for (int i = vfunction106(); i < vfunction11(); i++)
    {
        // HYPOTHESIS: the slot at 0x480 is named before the switch; the order in which the
        // loop steps its two pointers follows from it.
        float& r = field_480[i * 4];
        switch (fWeaponType)
        {
        case 8:
            field_470[i] = g_007a7fa8;
            break;
        case 9:
            field_470[i] = g_007a7fac;
            break;
        case 10:
            field_470[i] = g_007a7fb0;
            break;
        case 11:
            field_470[i] = g_007a7fbc;
            break;
        case 12:
            field_470[i] = g_007a7fb4;
            break;
        case 13:
            field_470[i] = g_007a7fb8;
            break;
        }
        if (fWeaponType == 12)
            r = g_007a7fb4;
        else if (fWeaponType == 13)
            r = g_007a7fb8;
    }
}

// FUNCTION: STARFLEETOP 0x004e23b5
float tPhaserBank::vfunction74(float param_1, float param_2)
{
    // HYPOTHESIS: draws up to param_1 into the object at 0x2c, limited by slot 70 and by the
    // room left below its maximum, and returns the part of param_1 not drawn.
    float max = ((fn_004e20f4_field2c_type*)field_2c)->vfunction123();
    float cur = ((fn_004e20f4_field2c_type*)field_2c)->vfunction117();
    float limit = vfunction70();
    float amount = limit < param_1 ? limit : param_1;
    if (cur >= max)
        return param_1;
    amount = amount * g_0090bed8.fn_00518603() * param_2;
    if (amount > max - cur)
        amount = max - cur;
    ((fn_004e20f4_field2c_type*)field_2c)->vfunction114(amount);
    return param_1 - amount / (g_0090bed8.fn_00518603() * param_2);
}

// FUNCTION: STARFLEETOP 0x004e245e
float tPhaserBank::vfunction143(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: the two parameters (ret 8) are unused; tBaseWeapon reads them as a bank and a mode.
    float max = ((fn_004e20f4_field2c_type*)field_2c)->vfunction123();
    float cur = ((fn_004e20f4_field2c_type*)field_2c)->vfunction117();
    float rate = ((fn_004e20f4_field2c_type*)field_2c)->vfunction112();
    float room = max - g_007a166c;
    if (cur < room)
        return rate * max;
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004e24b0
float tPhaserBank::vfunction135(unsigned char param_1)
{
    // HYPOTHESIS: param_1 is a bank index; returns the time until that bank can fire, given
    // the energy held by the object at 0x2c (slot 117) against its rate (slots 112 and 119).
    if (((fn_004e20f4_field2c_type*)field_2c)->vfunction117() > 1.0f)
        return field_470[param_1];
    if (((fn_004e20f4_field2c_type*)field_2c)->vfunction112() == 0.0f)
        return g_0079d508;
    // One expression that reads field_2c twice: the compiler loads it once for both calls and
    // also stores it to the stack slot that then holds the quotient.
    float t = 1.0f / ((fn_004e20f4_field2c_type*)field_2c)->vfunction112()
        * ((fn_004e20f4_field2c_type*)field_2c)->vfunction119();

    if (t > field_470[param_1])
        return t;
    return field_470[param_1];
}

// FUNCTION: STARFLEETOP 0x004e2542
void tPhaserBank::vfunction80()
{
    // HYPOTHESIS: the call to 0x004d8163 is tBaseWeapon's own slot 80; the loop then sets
    // the recovery timer of all four banks to the full time for the phaser type.
    tBaseWeapon::vfunction80();
    for (int i = 0; i < 4; i++)
    {
        // HYPOTHESIS: as in vfunction102, the slot at 0x480 is named before the switch; the
        // order in which the loop steps its two pointers follows from it.
        float& r = field_480[i * 4];
        switch (fWeaponType)
        {
        case 8:
            field_470[i] = g_007a7fa8;
            break;
        case 9:
            field_470[i] = g_007a7fac;
            break;
        case 10:
            field_470[i] = g_007a7fb0;
            break;
        case 11:
            field_470[i] = g_007a7fbc;
            break;
        case 12:
            field_470[i] = g_007a7fb4;
            break;
        case 13:
            field_470[i] = g_007a7fb8;
            break;
        }
        if (dc_IsPhaserG())
            r = g_007a7fb4;
    }
}

// FUNCTION: STARFLEETOP 0x004e25c0
float tPhaserBank::vfunction114(unsigned char param_1, int param_2, int param_3)
{
    // HYPOTHESIS: sums six table entries for the phaser type, starting at column param_3 and
    // row param_1; a column past the last moves the row on instead. param_2 is unused.
    // HYPOTHESIS: param_3 is an int of which only the low byte is used; a char parameter
    // compiles to the two byte operands of the column sum in the other order.
    float sum = 0.0f;
    for (int i = 1; i <= 6; i++)
    {
        unsigned char row = param_1;
        unsigned char col = i + param_3 - 1;
        if (col >= 6)
        {
            row = col + param_1 - 5;
            col = 5;
        }
        switch (fWeaponType)
        {
        case 8:
            if (param_1 <11)
                sum += dc_g_phaser1Damage[col][row];
            break;
        case 9:
            if (param_1 <8)
                sum += dc_g_phaser2Damage[col][row];
            break;
        case 10:
            if (param_1 <6)
                sum += dc_g_phaser3Damage[col][row];
            break;
        case 11:
            if (param_1 <13)
                sum += dc_g_phaser4Damage[col][row];
            break;
        case 12:
            if (param_1 <6)
                sum += dc_g_phaser3Damage[col][row] * 4;
            if (!vfunction134())
                sum = 0.0f;
            break;
        case 13:
            if (param_1 <8)
                sum += dc_g_phaserG2Damage[col][row] * 4;
            if (!vfunction134())
                sum = 0.0f;
            break;
        }
    }
    return sum * g_0079bc20;
}

// FUNCTION: STARFLEETOP 0x004e2711
float tPhaserBank::vfunction116(unsigned char param_1)
{
    // HYPOTHESIS: the value in the last column of the phaser type's table for row param_1,
    // the column that 0x004e25c0 clamps to.
    switch (fWeaponType)
    {
    case 8:
        return dc_g_phaser1Damage[5][param_1];
    case 9:
        return dc_g_phaser2Damage[5][param_1];
    case 10:
        return dc_g_phaser3Damage[5][param_1];
    case 11:
        return dc_g_phaser4Damage[5][param_1];
    case 12:
        if (!vfunction134())
            return 0.0f;
        return dc_g_phaser3Damage[5][param_1] * 4;
    case 13:
        if (!vfunction134())
            return 0.0f;
        return dc_g_phaserG2Damage[5][param_1] * 4;
    }
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004e27d3
float tPhaserBank::vfunction118(unsigned char param_1)
{
    // HYPOTHESIS: the value in the first column of the phaser type's table for row param_1;
    // for type 13 the original reads the same last-column entry as 0x004e2711.
    switch (fWeaponType)
    {
    case 8:
        return dc_g_phaser1Damage[0][param_1];
    case 9:
        return dc_g_phaser2Damage[0][param_1];
    case 10:
        return dc_g_phaser3Damage[0][param_1];
    case 11:
        return dc_g_phaser4Damage[0][param_1];
    case 12:
        if (!vfunction134())
            return 0.0f;
        return dc_g_phaser3Damage[0][param_1] * 4;
    case 13:
        if (!vfunction134())
            return 0.0f;
        return dc_g_phaserG2Damage[5][param_1] * 4;
    }
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004e2895
void tPhaserBank::fn_004e2895()
{
    // HYPOTHESIS: clears the object at 0x148 and fills it from the phaser type's table.
    field_148.fn_0050bfaa();
    field_148.fn_004d6fd4();
    switch (fWeaponType)
    {
    case 8:
        field_148.fn_004d6f22(dc_g_phaser1Ranges, 11);
        break;
    case 9:
        field_148.fn_004d6f22(dc_g_phaser2Ranges, 8);
        break;
    case 10:
        field_148.fn_004d6f22(dc_g_phaser3Ranges, 6);
        break;
    case 11:
        field_148.fn_004d6f22(dc_g_phaser4Ranges, 13);
        break;
    case 12:
        field_148.fn_004d6f22(dc_g_phaser3Ranges, 6);
        break;
    case 13:
        field_148.fn_004d6f22(dc_g_phaserG2Ranges, 8);
        break;
    }
}

// FUNCTION: STARFLEETOP 0x004e28fc
int tPhaserBank::vfunction136(char param_1)
{
    // HYPOTHESIS: fires the next ready bank, or with param_1 set up to five banks in a row;
    // returns 0 once a bank has fired, otherwise a reason code.
    bool fired = false;
    int result;
    int count = 0;
    while ((result = fn_004d87e3(0)) == 0x200)
    {
        if (!vfunction134())
        {
            result = 8;
            break;
        }
        if (fTarget == -1)
        {
            result = 0x40;
            break;
        }
        if (!vfunction132(0))
        {
            result = 4;
            break;
        }
        if (!vfunction64())
        {
            result = 0x20;
            break;
        }
        int status = vfunction133();
        if (status != 0)
        {
            result = (status >= 0) + 1;
            break;
        }
        if (dc_IsPhaserG())
        {
            int j = 0;
            int n = vfunction106();
            fired = true;
            for (; j < n * 4; j++)
            {
                if (field_480[j] < 1e-07f)
                {
                    field_480[j] = 0.0f;
                    field_4c8 = j / 4;
                    fn_004e3b3e(fn_004d786e());
                    field_4c0 = false;
                    if (!param_1)
                        break;
                    fn_004e39c1();
                }
            }
        }
        else
        {
            int i = 0;
            int n = vfunction106();
            fired = true;
            for (; i < n; i++)
            {
                if (field_470[i] < 1e-07f)
                {
                    field_470[i] = 0.0f;
                    field_4c8 = i;
                    fn_004e3b3e(fn_004d786e());
                    field_4c0 = false;
                    break;
                }
            }
        }
        count++;
        if (!param_1 || count >= 5)
            break;
    }
    if (fired)
    {
        field_46 = true;
        return 0;
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x004e2aaa
float tPhaserBank::fn_004e2aaa(int param_1, char param_2)
{
    // HYPOTHESIS: the first value of the table for the type at 0x0c; for types 46 to 48,
    // param_2 chooses between the table's first and second value. param_1 is not read.
    if (param_2)
    {
        switch (field_0c)
        {
        case 44:
            return dc_g_phaser1Ranges[0];
        case 45:
            return dc_g_phaser2Ranges[0];
        case 46:
            return dc_g_phaser3Ranges[0];
        case 47:
            return dc_g_phaser3Ranges[0];
        case 48:
            return dc_g_phaser3Ranges[0];
        case 49:
            return dc_g_phaser4Ranges[0];
        }
    }
    else
    {
        switch (field_0c)
        {
        case 44:
            return dc_g_phaser1Ranges[0];
        case 45:
            return dc_g_phaser2Ranges[0];
        case 46:
            return dc_g_phaser3Ranges[1];
        case 47:
            return dc_g_phaser3Ranges[1];
        case 48:
            return dc_g_phaser3Ranges[1];
        case 49:
            return dc_g_phaser4Ranges[0];
        }
    }
    return dc_g_phaser1Ranges[0];
}

// FUNCTION: STARFLEETOP 0x004e2b02
void tPhaserBank::vfunction39(float param_1)
{
    // HYPOTHESIS: the per-frame update: counts every bank's recovery timer down by the
    // elapsed time, then at most once per interval checks the owning ship.
    ((tRepairableShipSystem *)this)->tRepairableShipSystem::vfunction39(param_1);
    bool& used = field_4c0;
    if (used)
        used = false;
    if (!vfunction138())
        return;
    if (vfunction64() == true)
    {
        int n = vfunction106();
        for (int i = 0; i < n; i++)
        {
            if (field_470[i] > 0.0f)
            {
                field_470[i] -= param_1;
                if (field_470[i] < 0.0f)
                    field_470[i] = 0.0f;
            }
            if (dc_IsPhaserG())
            {
                for (int j = 0; j < 4; j++)
                {
                    field_480[i * 4 + j] -= param_1;
                    if (field_480[i * 4 + j] < 0.0f)
                        field_480[i * 4 + j] = 0.0f;
                }
            }
        }
    }
    if (dc_IsPhaserG())
        fn_004e39c1();
    else
        fn_004e340e();
    if (!vfunction134())
        return;
    fn_004e2b02_ship_type* ship = (fn_004e2b02_ship_type*)vfunction33();
    if (ship != 0 && ship->field_ad4 != 0)
    {
        if (!ship->field_ad4->vfunction161())
            return;
        if (ship->field_ad4->vfunction44() == true)
            return;
    }
    double now = g_00c7c148;
    if (now - field_4d0 < 100000.0 && !field_4d8)
        return;
    fn_0090be9c_type* source = g_0090be9c;
    double ratio = (double)source->vfunction7() / (double)source->field_20;
    field_4d8 = false;
    field_4d0 = ratio * 20000.0 + now;
    if (field_fc == 12 && vfunction134() == true && ship != 0)
    {
        if (ship->vfunction59() == -1 && ship->vfunction32() != true && ship->field_180 != 0)
        {
            int id = gObject_0090be60->fn_0042753a(ship->field_60);
            if (id > 0)
                fn_004e2cfb(id);
            fn_004e301e();
        }
    }
}

#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_00426ca8.h"

// HYPOTHESIS: a float constant (80.0) that follows the recovery times at 0x007a7fa8 to
// 0x007a7fbc in the original's read-only data, so a named one like them, not a literal.
extern const float g_007a7fc0;

// HYPOTHESIS: point defence: walks the param_1 entries of the team's target list (an entity ID
// and what is left to do to it), and fires the first ready bank at the first live target in
// range. The shot's damage comes off the entry, and a finished entry leaves the list. The symbol
// table lists the address under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e2cfb
void tPhaserBank::fn_004e2cfb(int param_1)
{
    fn_004e2b02_ship_type* owner = (fn_004e2b02_ship_type*)vfunction33();
    int team = owner->field_60;
    tObject_00426ca8_entry* targets = (tObject_00426ca8_entry*)gObject_0090be60->fn_0042750f(team);
    for (int n = 0; n < param_1; n++)
    {
        tEntity* entity = g_008e1060.mFindID(targets[n].field_0x0);
        if (entity == 0 || !entity->fIsAlive)
            continue;
        float range = g_008e1060.mGetDistanceFromEntities((tEntity*)owner, entity);
        if (range < g_007a7fc0)
            field_4d8 = true;
        // HYPOTHESIS: the int at +0x1bc is a weapon entity's type, 0 to 5 the plasma torpedoes;
        // tEntity_Weapon declares it as four chars.
        int type = *(int*)((tEntity_Weapon*)entity)->field_0x1bc;
        if (range < fn_004e2aaa(targets[n].field_0x4,
                type == 0 || type == 1 || type == 2 || type == 3 || type == 4 || type == 5))
        {
            tEntityShip* ship = (tEntityShip*)g_008e1060.fn_0042496f(targets[n].field_0x0);
            if (vfunction132((int)entity)
                && (((entity->fClassification & 4) && entity->fIsAlive == true)
                    || (ship != 0 && ship->fn_00419c87() == true && ship->fIsAlive == true)))
            {
                int kind = *(int*)((tEntity_Weapon*)entity)->field_0x1bc;
                if ((kind != 15 && kind != 16 && kind != 21 && kind != 22 && kind != 18 && kind != 40 && kind != 5)
                    || (ship != 0 && ship->fn_00419c87()))
                {
                    if (dc_IsPhaserG())
                    {
                        int i = 0;
                        int count = vfunction106();
                        for (; i < count; i++)
                        {
                            // HYPOTHESIS: the original clears entry i but tests bank i's first
                            // entry, i * 4.
                            if (field_480[i] < 1e-07f)
                                field_480[i] = 0.0f;
                            if (field_480[i * 4] == 0.0f)
                            {
                                field_4c8 = i;
                                int damage = fn_004e3598(targets[n].field_0x0, 1);
                                tNetMsg_kCreateDirect msg;
                                msg.field_0x4 = targets[n].field_0x0;
                                msg.field_0x8 = g_008e1060.mGetNextPlayerID();
                                msg.field_0xd = field_c4;
                                msg.field_0xc = (unsigned char)fWeaponType;
                                msg.field_0xe = field_fc;
                                msg.field_0x10 = damage;
                                msg.field_0x14 = (unsigned char)vfunction140();
                                gNetControl.mQueueMsg(&msg, 6, vfunction37(), 0.0);
                                targets[n].field_0x4 -= damage;
                                if (targets[n].field_0x4 <= 0)
                                    gObject_0090be60->fn_00427648(targets[n].field_0x0, team);
                                return;
                            }
                        }
                    }
                    else
                    {
                        int i = 0;
                        int count = vfunction106();
                        for (; i < count; i++)
                        {
                            if (field_470[i] < 1e-07f)
                            {
                                field_470[i] = 0.0f;
                                field_4c8 = i;
                                int damage = fn_004e3598(targets[n].field_0x0, 1);
                                tNetMsg_kCreateDirect msg;
                                msg.field_0x4 = targets[n].field_0x0;
                                msg.field_0x8 = g_008e1060.mGetNextPlayerID();
                                msg.field_0xd = field_c4;
                                msg.field_0xc = (unsigned char)fWeaponType;
                                msg.field_0xe = field_fc;
                                msg.field_0x10 = damage;
                                msg.field_0x14 = (unsigned char)vfunction140();
                                gNetControl.mQueueMsg(&msg, 6, vfunction37(), 0.0);
                                targets[n].field_0x4 -= damage;
                                if (targets[n].field_0x4 <= 0)
                                    gObject_0090be60->fn_00427648(targets[n].field_0x0, team);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

// HYPOTHESIS: a float constant (20.0) in the original's read-only data, as tPhaserXBank's
// 0x004e5958 reads it.
extern float g_007962fc;

// HYPOTHESIS: point defence against the entities on the owner's own list (tPhysicalEntity's
// pointer at +0x180 and count at +0x184): fires the first ready bank at the first target in range
// that the team's list does not hold yet, then takes the target off the team's list when the shot
// finishes it, or adds it with what is left to do to it. The symbol table lists the address under
// the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e301e
void tPhaserBank::fn_004e301e()
{
    tPhysicalEntity* owner = (tPhysicalEntity*)vfunction33();
    int team = owner->fTeam;
    int* targets = owner->field_0x180;
    int count;
    if (targets == 0 || (count = owner->field_0x184) == 0)
        return;
    for (int n = 0; n < count; n++)
    {
        tEntity* entity;
        tEntityShip* ship;
        // HYPOTHESIS: the int at +0x144, inside tBaseWeapon's pad_136, is the owning ship's ID,
        // which tBaseWeapon's constructor stores there.
        int relation = gObject_0090be60->fn_004275ae(*(int*)&pad_136[0x144 - 0x136], targets[n]);
        if (relation == 2 || relation == 3 || relation == 4 || relation == 7)
        {
            entity = 0;
            ship = 0;
        }
        else
        {
            entity = g_008e1060.mFindID(targets[n]);
            ship = (tEntityShip*)g_008e1060.fn_0042496f(targets[n]);
        }
        if ((entity != 0 && (entity->fClassification & 4) && entity->fIsAlive == true)
            || (ship != 0 && ship->fn_00419c87() == true && ship->fIsAlive == true))
        {
            float range = g_008e1060.mGetDistanceFromEntities(owner, entity);
            if (range < g_007a7fc0)
                field_4d8 = true;
            if (range >= g_007962fc)
                return;
            if (!gObject_0090be60->fn_00427623(targets[n], team)
                && vfunction132((int)entity)
                && (entity->fProperties & 2))
            {
                // HYPOTHESIS: the int at +0x1bc is a weapon entity's type, as in 0x004e2cfb.
                int kind = *(int*)((tEntity_Weapon*)entity)->field_0x1bc;
                if ((kind != 15 && kind != 16 && kind != 21 && kind != 22 && kind != 18 && kind != 40 && kind != 5)
                    || (ship != 0 && ship->fn_00419c87()))
                {
                    int left;
                    if (ship != 0)
                        left = ship->vfunction23() >> 7;
                    else
                        left = ((tPhysicalEntity*)entity)->vfunction23() >> 6;
                    if (vfunction132((int)entity))
                    {
                        int type = *(int*)((tEntity_Weapon*)entity)->field_0x1bc;
                        if (range < fn_004e2aaa(left,
                                type == 0 || type == 1 || type == 2 || type == 3 || type == 4 || type == 5))
                        {
                            if (dc_IsPhaserG())
                            {
                                int i = 0;
                                int banks = vfunction106();
                                for (; i < banks; i++)
                                {
                                    // HYPOTHESIS: as in 0x004e2cfb, the original clears entry i
                                    // but tests bank i's first entry, i * 4.
                                    if (field_480[i] < 1e-07f)
                                        field_480[i] = 0.0f;
                                    if (field_480[i * 4] == 0.0f)
                                    {
                                        field_4c8 = i;
                                        int damage = fn_004e3598(targets[n], 1);
                                        tNetMsg_kCreateDirect msg;
                                        msg.field_0x4 = targets[n];
                                        msg.field_0x8 = g_008e1060.mGetNextPlayerID();
                                        msg.field_0xd = field_c4;
                                        msg.field_0xc = (unsigned char)fWeaponType;
                                        msg.field_0xe = field_fc;
                                        msg.field_0x10 = damage;
                                        msg.field_0x14 = (unsigned char)vfunction140();
                                        gNetControl.mQueueMsg(&msg, 6, vfunction37(), 0.0);
                                        if (left <= damage)
                                            gObject_0090be60->fn_00427648(targets[n], team);
                                        else
                                            gObject_0090be60->fn_0042755c(team, targets[n], left - damage);
                                        return;
                                    }
                                }
                            }
                            else
                            {
                                int i = 0;
                                int banks = vfunction106();
                                for (; i < banks; i++)
                                {
                                    if (field_470[i] < 1e-07f)
                                    {
                                        field_470[i] = 0.0f;
                                        field_4c8 = i;
                                        int damage = fn_004e3598(targets[n], 1);
                                        tNetMsg_kCreateDirect msg;
                                        msg.field_0x4 = targets[n];
                                        msg.field_0x8 = g_008e1060.mGetNextPlayerID();
                                        msg.field_0xd = field_c4;
                                        msg.field_0xc = (unsigned char)fWeaponType;
                                        msg.field_0xe = field_fc;
                                        msg.field_0x10 = damage;
                                        msg.field_0x14 = (unsigned char)vfunction140();
                                        gNetControl.mQueueMsg(&msg, 6, vfunction37(), 0.0);
                                        if (left <= damage)
                                            gObject_0090be60->fn_00427648(targets[n], team);
                                        else
                                            gObject_0090be60->fn_0042755c(team, targets[n], left - damage);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x004e3477
bool tPhaserBank::vfunction134()
{
    // HYPOTHESIS: true when the bank can fire: enough charge for the type held in fWeaponType,
    // and a bank whose recovery timer has run out.
    int i = 0;
    bool result = false;
    if (!field_4c0 && vfunction106() > 0 && vfunction64())
    {
        if (((fn_004e20f4_field2c_type*)field_2c)->vfunction117() >= (fWeaponType == 12 ? field_38 * 0.25f : field_38)
            || ((fn_004e20f4_field2c_type*)field_2c)->vfunction117() >= (fWeaponType == 13 ? field_38 * 0.25f : field_38))
        {
            int n = vfunction106();
            for (; i < n; i++)
            {
                if (fWeaponType == 12 || fWeaponType == 13)
                {
                    if (field_480[i * 4] < 1e-06)
                        result = true;
                    break;
                }
                if (field_470[i] < 1e-06)
                {
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x004e3572
void tPhaserBank::vfunction65(char param_1)
{
    if (param_1 == 13)
        field_fc = 0;
    else if (field_fc != 12)
        field_fc = param_1;
}

// FUNCTION: STARFLEETOP 0x004e39c1
void tPhaserBank::fn_004e39c1()
{
    // HYPOTHESIS: sorts the timers of phaser types 12 and 13, four to a bank: first each bank's
    // four in ascending order, then the banks by their lowest.
    if (fWeaponType == 12 || fWeaponType == 13)
    {
        int n = vfunction106();
        int i;
        for (i = 0; i < n * 4; i += 4)
        {
            for (int j = 0; j < 4; j++)
            {
                for (int k = j + 1; k < 4; k++)
                {
                    if (field_480[i + j] > field_480[i + k])
                        fn_004d871f(&field_480[i + j], &field_480[i + k]);
                }
            }
        }
        for (i = 0; i < n * 4; i += 4)
        {
            for (int k = i + 4; k < n * 4; k += 4)
            {
                if (field_480[i] > field_480[k])
                {
                    for (int m = 0; m < 4; m++)
                        fn_004d871f(&field_480[i + m], &field_480[k + m]);
                }
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x004e3acd
int tPhaserBank::vfunction133()
{
    // HYPOTHESIS: returns 1 while the target is beyond the reach of the phaser type.
    field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
    switch (fWeaponType)
    {
    default:
        return 1;
    case 11:
        if (field_f4 > 1000.0f)
            return 1;
        break;
    case 10:
    case 12:
        if (field_f4 > 150.0f)
            return 1;
        break;
    case 9:
    case 13:
        if (field_f4 > 500.0f)
            return 1;
        break;
    case 8:
        if (field_f4 > 750.0f)
            return 1;
        break;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x004e568c
float tPhaserBank::vfunction70()
{
    // HYPOTHESIS: the same test as slot 143 without its parameters: the rate the object at
    // 0x2c can take while it is below its maximum by more than the margin, else zero.
    float max = ((fn_004e20f4_field2c_type*)field_2c)->vfunction123();
    float cur = ((fn_004e20f4_field2c_type*)field_2c)->vfunction117();
    float rate = ((fn_004e20f4_field2c_type*)field_2c)->vfunction112();
    float room = max - g_007a166c;
    if (cur < room)
        return rate * max;
    return 0.0f;
}
