#include "unsorted/tPhaserXBank.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
extern double g_00799f68;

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

// HYPOTHESIS: sends the create message for the bank's shot to its target, delayed by the
// frame time plus one and a half times the argument, as tPhaserB's 0x004e5022.
// FUNCTION: STARFLEETOP 0x004e5c80
void tPhaserXBank::fn_004e5c80(float param_1)
{
	int value = fn_004e5958(-1);
	tNetMsg_kCreateDirect msg;
	msg.field_0x4 = fTarget;
	msg.field_0x8 = g_008e1060.mGetNextPlayerID();
	// MATCH-ONLY: the byte at +0xc4 lies in tBaseWeapon's unnamed padding.
	msg.field_0xd = field_c4;
	msg.field_0xc = (unsigned char)fWeaponType;
	msg.field_0xe = field_fc;
	msg.field_0x10 = value;
	msg.field_0x14 = (unsigned char)vfunction140();
	fn_0090be9c_type *source = g_0090be9c;
	unsigned int count = source->vfunction7();
	unsigned int frame = (int)(count * g_00799f68 / source->field_20);
	gNetControl.mQueueMsg(&msg, 6, vfunction37(), param_1 * 1.5f + (frame + 1) * 50);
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

// HYPOTHESIS: the range within which the bank fires at a target with param_1 left to do to it;
// the X bank always answers with the first limit of its table. Its one known caller, 0x004e5e8c,
// passes an int and has the bank in ecx.
// FUNCTION: STARFLEETOP 0x004e5e83
float tPhaserXBank::fn_004e5e83(int param_1)
{
    return g_00856fa0[0];
}
