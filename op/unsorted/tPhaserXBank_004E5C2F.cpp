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

#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_00426ca8.h"

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
// HYPOTHESIS: a float constant (80.0) in the original's read-only data, as tPhaserBank's
// 0x007a7fc0; not a pooled literal, since the same value has two addresses.
extern const float g_007a87b4;

// HYPOTHESIS: the per-frame update, as tPhaserBank's 0x004e2b02: counts the banks' recovery
// timers down, then at most once per interval does the point defence that tPhaserBank keeps in
// 0x004e2cfb (the team's target list) and 0x004e301e (the owner's own list).
// FUNCTION: STARFLEETOP 0x004e5e8c
void tPhaserXBank::vfunction39(float param_1)
{
    ((tRepairableShipSystem *)this)->tRepairableShipSystem::vfunction39(param_1);
    bool& used = field_480;
    if (used)
        used = false;
    if (!field_48c)
    {
        field_48c = true;
        field_cc *= 3;
    }
    int n = vfunction11();
    for (int j = 0; j < n; j++)
    {
        if (field_470[j] > 0.0f)
        {
            field_470[j] -= param_1;
            if (field_470[j] < 0.0f)
                field_470[j] = 0.0f;
        }
    }
    fn_004e2b02_ship_type* owner = (fn_004e2b02_ship_type*)vfunction33();
    if (owner != 0 && !owner->field_ad4->vfunction161())
        return;
    double now = g_00c7c148;
    if (now - field_490 < 100000.0 && !field_498)
        return;
    fn_0090be9c_type* source = g_0090be9c;
    double ratio = (double)source->vfunction7() / (double)source->field_20;
    field_498 = false;
    field_490 = ratio * 20000.0 + now;
    fn_004e6461();
    if (field_fc == 12 && vfunction134() == true && owner != 0
        && owner->vfunction59() == -1 && owner->vfunction32() != true)
    {
        int team = owner->field_60;
        int count = gObject_0090be60->fn_0042753a(team);
        if (count > 0)
        {
            tObject_00426ca8_entry* targets = (tObject_00426ca8_entry*)gObject_0090be60->fn_0042750f(team);
            for (int k = 0; k < count; k++)
            {
                tEntity* entity = g_008e1060.mFindID(targets[k].field_0x0);
                if (entity == 0)
                    continue;
                float range = g_008e1060.mGetDistanceFromEntities((tEntity*)owner, entity);
                if (range < g_007a87b4)
                    field_498 = true;
                if (range < fn_004e5e83(targets[k].field_0x4))
                {
                    tEntityShip* ship = (tEntityShip*)g_008e1060.fn_0042496f(targets[k].field_0x0);
                    if (((entity->fClassification & 4) && vfunction132((int)entity) && (entity->fProperties & 2))
                        || (ship != 0 && ship->fn_00419c87()))
                    {
                        // HYPOTHESIS: the int at +0x1bc is a weapon entity's type, as in
                        // tPhaserBank's 0x004e2cfb.
                        int kind = *(int*)((tEntity_Weapon*)entity)->field_0x1bc;
                        if ((kind != 15 && kind != 16 && kind != 21 && kind != 22 && kind != 18)
                            || (ship != 0 && ship->fn_00419c87()))
                        {
                            int i = 0;
                            int banks = vfunction10();
                            for (; i < banks; i++)
                            {
                                if (field_470[i] < 1e-07f)
                                {
                                    field_470[i] = 0.0f;
                                    field_488 = i;
                                    int damage = fn_004e5958(targets[k].field_0x0);
                                    tNetMsg_kCreateDirect msg;
                                    msg.field_0x4 = targets[k].field_0x0;
                                    msg.field_0x8 = g_008e1060.mGetNextPlayerID();
                                    msg.field_0xd = field_c4;
                                    msg.field_0xc = (unsigned char)fWeaponType;
                                    msg.field_0xe = field_fc;
                                    msg.field_0x10 = damage;
                                    msg.field_0x14 = (unsigned char)vfunction140();
                                    gNetControl.mQueueMsg(&msg, 6, vfunction37(), 0.0);
                                    targets[k].field_0x4 -= damage;
                                    if (targets[k].field_0x4 <= 0)
                                        gObject_0090be60->fn_00427648(targets[k].field_0x0, team);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
        // MATCH-ONLY: declared here rather than in the loop, with the loop's early continue and the
        // subtraction from left; without them VC6 keeps the list pointer in ebx instead of ship.
        tEntityShip* ship;
        tEntity* entity;
        int left;
        int* contacts =((tPhysicalEntity*)owner)->field_0x180;
        int contactCount;
        if (contacts == 0 || (contactCount = ((tPhysicalEntity*)owner)->field_0x184) == 0)
            return;
        for (int m = 0; m < contactCount; m++)
        {
            // HYPOTHESIS: the int at +0x144, inside tBaseWeapon's pad_136, is the owning ship's
            // ID, as in tPhaserBank's 0x004e301e.
            int relation = gObject_0090be60->fn_004275ae(*(int*)&pad_136[0x144 - 0x136], contacts[m]);
            if (relation != 2 && relation != 3 && relation != 4 && relation != 7)
            {
                entity = g_008e1060.mFindID(contacts[m]);
                ship = (tEntityShip*)g_008e1060.fn_0042496f(contacts[m]);
            }
            else
            {
                entity = 0;
                ship = 0;
            }
            if ((entity == 0 || !(entity->fClassification & 4)) && (ship == 0 || !ship->fn_00419c87()))
                continue;
            float range = g_008e1060.mGetDistanceFromEntities((tEntity*)owner, entity);
            if (range < g_007a87b4)
                field_498 = true;
            if (range >= g_00856fa0[5])
                return;
            if (!gObject_0090be60->fn_00427623(contacts[m], team)
                && vfunction132((int)entity)
                && (entity->fProperties & 2))
            {
                int kind = *(int*)((tEntity_Weapon*)entity)->field_0x1bc;
                if ((kind != 15 && kind != 16 && kind != 21 && kind != 22 && kind != 18)
                    || (ship != 0 && ship->fn_00419c87()))
                {
                    if (ship != 0)
                        left = ship->vfunction23() >> 7;
                    else
                        left = ((tPhysicalEntity*)entity)->vfunction23() >> 6;
                    if (range < fn_004e5e83(left))
                    {
                        int i = 0;
                        int banks = vfunction10();
                        for (; i < banks; i++)
                        {
                            if (field_470[i] < 1e-07f)
                            {
                                field_470[i] = 0.0f;
                                field_488 = i;
                                int damage = fn_004e5958(contacts[m]);
                                tNetMsg_kCreateDirect msg;
                                msg.field_0x4 = contacts[m];
                                msg.field_0x8 = g_008e1060.mGetNextPlayerID();
                                msg.field_0xd = field_c4;
                                msg.field_0xc = (unsigned char)fWeaponType;
                                msg.field_0xe = field_fc;
                                msg.field_0x10 = damage;
                                msg.field_0x14 = (unsigned char)vfunction140();
                                gNetControl.mQueueMsg(&msg, 6, vfunction37(), 0.0);
                                if (left <= damage)
                                    gObject_0090be60->fn_00427648(contacts[m], team);
                                else
                                {
                                    left -= damage;
                                    gObject_0090be60->fn_0042755c(team, contacts[m], left);
                                }
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
