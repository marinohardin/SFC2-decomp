#include "unsorted/tPhaserXBank.h"

// The eleven range limits the X bank hands to fn_004d6f22, and its damage table: a row for each
// step, a column for each range limit.
extern const float g_00856fa0[];
extern unsigned char g_00856f5c[6][11];

// FUNCTION: STARFLEETOP 0x004e5c2f
int tPhaserXBank::fn_004e5c2f(int param_1, int param_2)
{
    float range = param_2;
    int column = 0;
    while (range >= g_00856fa0[column])
    {
        column++;
        if (column >= 11)
            return 0;
    }
    while (param_1 > 6)
    {
        param_1--;
        column++;
        if (column >= 11)
            return 0;
    }
    return g_00856f5c[param_1 - 1][column];
}

// FUNCTION: STARFLEETOP 0x004e5d4b
int tPhaserXBank::vfunction136(char param_1)
{
    // HYPOTHESIS: fires the next ready bank, as tPhaserBank's 0x004e28fc; returns 0 once a bank
    // has fired, otherwise a reason code.
    bool fired = false;
    int result;
    int count = 0;
    while ((result = fn_004d87e3(0)) == 0x200)
    {
        if (!vfunction134() || vfunction106() <= 0)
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
        int i = 0;
        int n = vfunction10();
        fired = true;
        for (; i < n; i++)
        {
            if (field_470[i] < 1e-07f)
            {
                field_470[i] = 0.0f;
                field_488 = i;
                fn_004e5c80(fn_004d786e());
                field_480 = false;
                break;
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

// HYPOTHESIS: the original ends in ret 4, so this is a member taking one unused
// argument, likely a float (unsigned char) virtual of tPhaserXBank, whose class is
// declared only in tPhaserXBank.cpp; written free until it can move there.
// FUNCTION: STARFLEETOP 0x004e5e83
float fn_004e5e83()
{
    return g_00856fa0[0];
}
