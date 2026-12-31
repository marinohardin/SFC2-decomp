// tEntityControlShip

#include "Source/network/NetMsgClass.h"
#include "unsorted/tEntity.h"
// HYPOTHESIS: 0x00419c87 is tEntityShip's (the symbol table places it there); the callers below
// cast their stand-in to it.
#include "unsorted/tEntityShip.h"
#include <math.h>

// tEntityControl is in unsorted/tEntityControl.h, tEntityControlShip and the stand-ins it
// uses in unsorted/tEntityControlShip.h; empty lines keep the line numbers.
#include "unsorted/tEntityControlShip.h"
















// HYPOTHESIS: returns whether the third argument lies between the first two;
// 0x00421e76 calls it as (-22, 22, value).
bool fn_00415450(short param_1, short param_2, short param_3);













































































// HYPOTHESIS: returns the angle of the direction (x, y), in 0x2000 units to
// the turn, as 0x00421ea9 masks it.
short ArcTangent(float x, float y);








































































































#include "unsorted/tObject_008e0f54.h"
// The class is in unsorted/tObject_008e0f54.h; empty lines keep the line numbers.








extern tObject_008e0f54 g_008e0f54;

#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"
extern tEntityMgr gEntityMgr_008e1060;
















































// FUNCTION: STARFLEETOP 0x004177c8
void tEntityControlShip::fn_004177c8(int param_1, int param_2, int param_3, int param_4)
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0042190c
void fn_0042190c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix of unknown name; its initializer is tMatrix's default constructor.
// FUNCTION: STARFLEETOP 0x0042191d
tMatrix g_008e0ff0;

// FUNCTION: STARFLEETOP 0x0042192f
tEntityControlShip::tEntityControlShip(tEntity *entity)
    : tEntityControl(entity)
{
    m_04 = entity;
    m_10 = -1.0;
    m_5e = 0;
    m_18.mSet(0.0f, 0.0f, 0.0f);
    m_24.mSet(0.0f, 0.0f, 0.0f);
    m_30.mSet(0.0f, 0.0f, 0.0f);
    m_3c.mSet(0.0f, 0.0f, 0.0f);
    // HYPOTHESIS: reset before being copied from the ship just below.
    m_4a = 0;
    m_4c = 0;
    m_4e = 0;
    m_48 = 0;
    m_5c = 0;
    m_5d = 0;
    m_08 = 0;
    m_0c = 0;
    m_4a = ((tObject_00421939_ship *)m_04)->m_92;
    m_4c = ((tObject_00421939_ship *)m_04)->m_90;
    m_4e = ((tObject_00421939_ship *)m_04)->m_94;
    g_008e0f54.m_00 = 0xe3;
    g_008e0f54.m_02 = 0x400;
    g_008e0f54.m_04 = 0x800;
    g_008e0f54.m_06 = 0x1000;
    g_008e0f54.m_08[0] = 0.0f;
    g_008e0f54.m_08[1] = 0.0f;
    g_008e0f54.m_08[2] = 0.0f;
    g_008e0f54.m_08[3] = 0.0f;
    g_008e0f54.m_08[4] = 0.0f;
    g_008e0f54.m_08[5] = 0.0f;
    g_008e0f54.m_08[6] = 0.0f;
    g_008e0f54.m_08[7] = 0.0f;
    g_008e0f54.m_08[8] = 0.0f;
    g_008e0f54.m_08[9] = 0.0f;
    g_008e0f54.m_08[10] = 0.0f;
    g_008e0f54.m_08[11] = 0.0f;
    g_008e0f54.m_08[12] = 0.0f;
    g_008e0f54.m_08[13] = 0.0f;
    g_008e0f54.m_08[14] = 0.0f;
    g_008e0f54.m_08[15] = 0.0f;
    g_008e0f54.m_08[16] = 0.0f;
    g_008e0f54.m_08[17] = 0.0f;
    g_008e0f54.m_08[18] = 0.0f;
    g_008e0f54.m_08[19] = 0.0f;
    g_008e0f54.m_08[20] = 0.0f;
    g_008e0f54.m_08[21] = 0.0f;
    g_008e0f54.m_08[22] = 0.0f;
    g_008e0f54.m_08[23] = 0.0f;
    g_008e0f54.m_08[24] = 0.0f;
    g_008e0f54.m_08[25] = 0.0f;
    g_008e0f54.m_08[26] = 0.0f;
    g_008e0f54.m_08[27] = 0.0f;
    g_008e0f54.m_08[28] = 0.0f;
    g_008e0f54.m_08[29] = 0.0f;
    g_008e0f54.m_08[30] = 0.0f;
    g_008e0f54.m_08[31] = 0.0f;
    m_60 = 0.0;
}


// FUNCTION: STARFLEETOP 0x00421b42
void tEntityControlShip::fn_00421b42(short param_1, int param_2)
{
    fn_00421d83(0);
    tObject_0042310b_entry *entry = m_50.fn_0042310b(this);
    entry->m_00 = 0;
    entry->m_20 = 0;
    entry->m_14 = param_1;
    entry->m_1c = param_2;
    int index = ((tObject_00421939_ship *)m_04)->m_a40 - 1;
    if (index < 0) {
        index = 0;
    }
    // HYPOTHESIS: the 32 floats are a table of four per row, one row per
    // value of the ship's field 0xa40.
    entry->m_28 = g_008e0f54.m_08[index * 4 + fn_00423025(entry)];
    entry->m_30 = 0.0;
    if (param_1 == -1) {
        m_50.fn_00423142();
    } else {
        m_50.fn_00423165(entry);
    }
}

// FUNCTION: STARFLEETOP 0x00421bbe
void tEntityControlShip::fn_00421bbe(tPoint3 param_1)
{
    fn_00421d83(0);
    tObject_0042310b_entry *entry = m_50.fn_0042310b(this);
    entry->m_00 = 1;
    entry->m_08.x = param_1.x;
    entry->m_08.y = param_1.y;
    entry->m_08.z = param_1.z;
    entry->m_04 = 10.0f;
    entry->m_18 = gObject_008e1060.fn_004239d6();
    entry->m_1c = -1;
    entry->m_20 = 0;
    int index = ((tObject_00421939_ship *)m_04)->m_a40 - 1;
    if (index < 0) {
        index = 0;
    }
    entry->m_28 = g_008e0f54.m_08[index * 4 + fn_00423025(entry)];
    entry->m_30 = 0.0;
    if (m_50.m_00 && m_50.m_00->m_00 == 1) {
        m_50.fn_00423232(entry);
    } else {
        m_50.fn_00423165(entry);
    }
}

// FUNCTION: STARFLEETOP 0x00421c5b
void tEntityControlShip::fn_00421c5b(tPoint3 param_1)
{
    tObject_0042310b_entry *entry = m_50.fn_0042310b(this);
    entry->m_00 = 4;
    entry->m_08 = param_1;
    entry->m_04 = 5.0f;
    entry->m_1c = -1;
    m_50.fn_00423165(entry);
}

// FUNCTION: STARFLEETOP 0x00421c99
void tEntityControlShip::fn_00421c99(int param_1)
{
    fn_00421d83(2);
    tObject_0042310b_entry *entry = m_50.fn_0042310b(this);
    entry->m_00 = 2;
    entry->m_08.mSet(0.0f, 0.0f, 0.0f);
    entry->m_20 = 0;
    entry->m_1c = param_1;
    entry->m_04 = 0.0f;
    int index = ((tObject_00421939_ship *)m_04)->m_a40 - 1;
    if (index < 0) {
        index = 0;
    }
    entry->m_28 = g_008e0f54.m_08[index * 4 + fn_00423025(entry)];
    entry->m_30 = 0.0;
    m_50.fn_00423165(entry);
}

// FUNCTION: STARFLEETOP 0x00421d0d
void tEntityControlShip::fn_00421d0d(int param_1)
{
    fn_00421d83(1);
    tObject_0042310b_entry *entry = m_50.fn_0042310b(this);
    entry->m_00 = 3;
    entry->m_08.mSet(0.0f, 0.0f, 0.0f);
    entry->m_20 = 0;
    entry->m_1c = param_1;
    entry->m_04 = 0.0f;
    int index = ((tObject_00421939_ship *)m_04)->m_a40 - 1;
    if (index < 0) {
        index = 0;
    }
    entry->m_28 = g_008e0f54.m_08[index * 4 + fn_00423025(entry)];
    entry->m_30 = 0.0;
    m_50.fn_00423165(entry);
}

// FUNCTION: STARFLEETOP 0x00421d83
void tEntityControlShip::fn_00421d83(int param_1)
{
    if (m_08 == 1 && m_50.m_00 != 0) {
        ((tObject_00421939_ship *)m_04)->fn_004102fe(0x1000, m_50.m_00->m_1c, 0, 0, 0);
    }
    m_08 = param_1;
    m_0c = param_1;
}

// FUNCTION: STARFLEETOP 0x00421db6
void tEntityControlShip::fn_00421db6()
{
    m_18 = ((tObject_00421939_ship *)m_04)->m_8cc;
    m_24 = ((tObject_00421939_ship *)m_04)->m_8d8;
    m_30 = ((tObject_00421939_ship *)m_04)->fCurrPos;
    m_3c = ((tObject_00421939_ship *)m_04)->fLastPos;
    m_4a = ((tObject_00421939_ship *)m_04)->m_92;
    m_4c = ((tObject_00421939_ship *)m_04)->m_90;
    m_4e = ((tObject_00421939_ship *)m_04)->m_94;
}

// HYPOTHESIS: the analysis puts this function at 0x00421e45, but the exe's
// bytes show it begins at 0x00421e3b with the EH prolog; from 0x00421e45 on
// the original and this build agree byte for byte.
// FUNCTION: STARFLEETOP 0x00421b26
// FUNCTION: STARFLEETOP 0x00421e3b
tEntityControlShip::~tEntityControlShip()
{
}

// FUNCTION: STARFLEETOP 0x00421e76
void tEntityControlShip::fn_00421e76(tObject_0042310b_entry *entry)
{
    short value = fn_00422157(entry);
    if (!fn_00415450(-22, 22, value)) {
        fn_004222e8(value, 0);
    } else {
        fn_004222e8(0, 0);
    }
}

// FUNCTION: STARFLEETOP 0x00421ea9
// HYPOTHESIS: steers the ship to a point beside the entry's target, 45 degrees
// round from the line between them, and slows it once it is there.
void tEntityControlShip::fn_00421ea9(tObject_0042310b_entry *entry)
{
    tEntity *target = (tEntity *)gEntityMgr_008e1060.fn_0042496f(entry->m_1c);
    if (target) {
        tPoint3 point(0.0f, 0.0f, 0.0f);
        tObject_00421ea9_part *part = ((tObject_00421939_ship *)m_04)->m_ad4->vfunction27();
        tPoint3 offset = m_30 - target->fCurrPos;
        offset.mNormalize();
        float range = target->vfunction14() * 2.5f + 5.0;
        offset = offset * range;
        // The sine and the cosine of -45 degrees.
        static float s_a = (float)sin(kPi * -0.25);
        static float s_b = (float)cos(kPi * -0.25);
        point.x = s_b * offset.x - s_a * offset.y;
        point.y = s_b * offset.y + s_a * offset.x;
        point = point + target->fCurrPos;
        tPoint3 delta = point - m_30;
        float distance = delta.mLength();
        if (distance <= range) {
            ((tPhysicalEntity *)m_04)->fn_004102d9(0x800, entry->m_1c, 0, 0, 0);
        }
        int playerID = ((tObject_00525081 *)&gEntityMgr_008e1060)->fn_00525081();
        if (distance <= 20.0 && part->m_18 >= 10.0 && playerID == ((tObject_00421939_ship *)m_04)->fID) {
            tNetMsg_kAdjustSpeed msg;
            msg.field_0x4 = 10.0f;
            gNetControl.mQueueMsg(&msg, tNetMsg::kAdjustSpeedAbs, playerID, 250.0);
        }
        delta.mNormalize();
        int angle = ArcTangent(delta.x, delta.y) & 0x1fff;
        m_48 = m_4c;
        int turn = (m_48 - angle) & 0x1fff;
        entry->m_14 = angle;
        fn_004222e8(turn, 0);
    } else {
        fn_00421b42(m_48, 0);
    }
}

// FUNCTION: STARFLEETOP 0x004220d5
// HYPOTHESIS: turns the ship towards the entry's target.
void tEntityControlShip::fn_004220d5(tObject_0042310b_entry *entry)
{
    tEntity *target = (tEntity *)gObject_008e1060.fn_0042496f(entry->m_1c);
    if (target) {
        tPoint3 delta = target->fCurrPos - m_30;
        delta.mNormalize();
        int angle = ArcTangent(delta.x, delta.y) & 0x1fff;
        m_48 = m_4c;
        int turn = (m_48 - angle) & 0x1fff;
        entry->m_14 = angle;
        fn_004222e8(turn, 0);
    } else {
        fn_00421b42(m_48, 0);
    }
}

// FUNCTION: STARFLEETOP 0x00422157
short tEntityControlShip::fn_00422157(tObject_0042310b_entry *entry)
{
    if (entry) {
        if (entry->m_00 == 1) {
            return fn_004221a3(entry->m_08);
        }
        m_48 = m_4c;
        short turn = m_48 - entry->m_14;
        return turn & 0x1fff;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00422187
// HYPOTHESIS: turns the ship towards a point.
void tEntityControlShip::fn_00422187(tPoint3 &point)
{
    fn_004222e8(fn_004221a3(point), 0);
}

// FUNCTION: STARFLEETOP 0x004221a3
short tEntityControlShip::fn_004221a3(tPoint3 &point)
{
    tPoint3 delta = point - m_30;
    delta.mNormalize();
    int angle = ArcTangent(delta.x, delta.y) & 0x1fff;
    m_48 = m_4c;
    return (m_48 - angle) & 0x1fff;
}

// FUNCTION: STARFLEETOP 0x004221f5
void tEntityControlShip::fn_004221f5(tObject_0042310b_entry *entry)
{
    fn_004222e8((m_4c - entry->m_14) & 0x1fff, entry->m_1c);
}

// FUNCTION: STARFLEETOP 0x00422214
void tEntityControlShip::fn_00422214()
{
    fn_004222e8((m_4c - m_48) & 0x1fff, 0);
}

// HYPOTHESIS: a global object at 0x0090bed8; only its method 0x0051bc19,
// which returns a float, is called here.
class tObject_0090bed8 {
public:
    float fn_0051bc19();
    char pad_00[0x08];
    // HYPOTHESIS: a fraction that 0x004222e8 keeps only inside [0, 0.25).
    float m_08;
};

extern tObject_0090bed8 gObject_0090bed8;

// HYPOTHESIS: 33 factors from 0.2 rising to 1.0, indexed by a ratio that
// 0x0042222a computes.
extern float g_0083db4c[33];

// FUNCTION: STARFLEETOP 0x0042222a
float tEntityControlShip::fn_0042222a(float param_1, float *param_2)
{
    float scale = ((tObject_00421939_ship *)m_04)->m_8c4;
    float divisor = ((tObject_00421939_ship *)m_04)->vfunction54();
    if (divisor == 0.0f) {
        divisor = 1.0f;
    }
    int index = (int)(param_1 / (divisor * 10.0f));
    float factor;
    if (m_5c) {
        factor = 1.0f;
    } else if (index < 33 && index >= 0) {
        factor = g_0083db4c[index];
    } else {
        factor = 0.0f;
    }
    // HYPOTHESIS: 8192 / 360 converts degrees to the 0x2000 units of a turn.
    float value = gObject_0090bed8.fn_0051bc19() * factor * scale * (8192.0 / 360.0);
    float result;
    if (m_5c) {
        result = (short)value * 6.0f;
    } else {
        result = (short)value;
    }
    if (param_2) {
        if (m_5c) {
            *param_2 = factor * 5.0f;
        } else {
            *param_2 = factor;
        }
    }
    return result;
}

// HYPOTHESIS: clamps the short it is given the address of; called by
// 0x004222e8, which cleans the stack after it.
void fn_00422565(short *param_1);

// FUNCTION: STARFLEETOP 0x004222e8
// HYPOTHESIS: sets the ship's turn for a heading error of param_1, in 0x2000
// units to the turn; param_2 forces the direction when it is not zero.
void tEntityControlShip::fn_004222e8(short param_1, int param_2)
{
    float turn = 0.0f;
    float rate = ((tObject_00421939_ship *)m_04)->m_8a4;
    int index = ((tObject_00421939_ship *)m_04)->m_a40 - 1;
    float factor = rate * 0.0032258064f;
    if (index < 0) {
        index = 0;
    }
    short limit;
    switch (index) {
    case 0:
        if (((tEntityShip *)m_04)->fn_00419c87()) {
            limit = 0x1c7;
            factor *= 6.5f;
        } else if (((tObject_00421939_ship *)m_04)->m_874 == 1) {
            limit = 0x1c7;
            factor *= 4.5f;
        } else {
            limit = 0x1c7;
            factor *= 1.5f;
        }
        break;
    case 1:
        limit = 0x1c7;
        factor *= 1.4f;
        break;
    case 2:
        limit = 0x155;
        factor *= 1.2f;
        break;
    case 3:
        limit = 0xe3;
        break;
    case 4:
        factor *= 0.8f;
        limit = 0xe3;
        break;
    default:
        factor *= 0.6f;
        limit = 0xe3;
        break;
    }
    if (m_5c) {
        factor *= 1.5;
    }
    float maxTurn = fn_0042222a(rate, NULL);
    m_5e = 0;
    if (param_1 != 0 && maxTurn != 0.0f) {
        float fraction = gObject_0090bed8.m_08;
        if (fraction < 0.0f || fraction >= 0.25f) {
            fraction = 0.0f;
        }
        if ((param_1 <= 0x1000 && param_2 == 0) || param_2 < 0) {
            turn = -maxTurn;
            m_5e = (short)(factor * 455.0f);
            if (param_1 < limit) {
                turn *= 0.75f;
                if (param_1 < 0x9f) {
                    turn *= 0.75f;
                }
                if (-turn < 227.0f) {
                    turn = -227.0f;
                }
                m_5e = 0;
            }
            if (-(fraction * turn) > param_1 && fraction != 0.0f) {
                short amount = -param_1;
                fn_00422565(&amount);
            }
        } else {
            turn = maxTurn;
            m_5e = (short)(factor * -455.0f);
            if (0x2000 - param_1 < limit) {
                turn *= 0.75f;
                if (0x2000 - param_1 < 0x9f) {
                    turn *= 0.75f;
                }
                if (turn < 227.0f) {
                    turn = 227.0f;
                }
                m_5e = 0;
            }
            if (fraction * turn > 0x2000 - param_1 && fraction != 0.0f) {
                short amount = 0x2000 - param_1;
                fn_00422565(&amount);
            }
        }
    } else {
        m_5e = 0;
    }
    ((tObject_00421939_ship *)m_04)->m_8a8 = turn;
}

// FUNCTION: STARFLEETOP 0x00422565
void fn_00422565(short *param_1)
{
    if (*param_1 < 0) {
        if (-*param_1 <= 0x40) {
            *param_1 = -0x20;
        }
    } else if (*param_1 <= 0x40) {
        *param_1 = 0x20;
    }
}

// HYPOTHESIS: sets the ship's two rates towards the headings it is still
// turning through, each limited by a step that depends on the ship's field
// 0xa40, in 0x2000 units to the turn.
// FUNCTION: STARFLEETOP 0x0042258d
void tEntityControlShip::fn_0042258d()
{
    float fraction = gObject_0090bed8.m_08;
    short diff = (m_4a - m_5e) & 0x1fff;
    if (fraction < 0.0f || fraction >= 0.25) {
        fraction = 0.0f;
    }
    int index = ((tObject_00421939_ship *)m_04)->m_a40 - 1;
    if (index < 0) {
        index = 0;
    }
    float step;
    switch (index) {
    case 0:
        if (((tEntityShip *)m_04)->fn_00419c87()) {
            step = 9102.0f;
        } else if (((tObject_00421939_ship *)m_04)->m_874 == 1) {
            step = 8192.0f;
        } else {
            step = 7281.0f;
        }
        break;
    case 1:
        step = 6371.0f;
        break;
    case 2:
        step = 5461.0f;
        break;
    case 3:
        step = 4551.0f;
        break;
    case 4:
        step = 3640.0f;
        break;
    default:
        step = 2730.0f;
        break;
    }
    if (m_5c) {
        step *= 2.0f;
    }
    if (diff != 0) {
        if (diff < 0x1000) {
            if (diff >= step * fraction) {
                ((tObject_00421939_ship *)m_04)->m_8b0 = -step;
            } else {
                ((tObject_00421939_ship *)m_04)->m_8b0 = -diff;
            }
        } else {
            if (diff >= step * fraction) {
                ((tObject_00421939_ship *)m_04)->m_8b0 = step;
            } else {
                ((tObject_00421939_ship *)m_04)->m_8b0 = diff;
            }
        }
    }
    short turn = m_4e;
    if (turn != 0) {
        if (turn < 0x1000) {
            if (turn >= step * fraction) {
                ((tObject_00421939_ship *)m_04)->m_8ac = -step;
            } else {
                ((tObject_00421939_ship *)m_04)->m_8ac = -turn;
            }
        } else {
            // HYPOTHESIS: the original tests diff here, not turn.
            if (diff >= step * fraction) {
                ((tObject_00421939_ship *)m_04)->m_8ac = step;
            } else {
                ((tObject_00421939_ship *)m_04)->m_8ac = turn;
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x00422711
void tEntityControlShip::fn_00422711()
{
    fn_00421db6();
    fn_0042258d();
    fn_00422a36();
    fn_00422737();
    fn_00422edb();
}

#include "unsorted/tEntityMgr.h"
extern tEntityMgr gEntityMgr_008e1060;
#include "Tiger/tstring.h"
#include "unsorted/MapObject.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tShipCommand.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/fn_0090bed4_Object.h"
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its second argument, perhaps a colour
// (its bytes are 00 00 ff ff); tScrollText_Base declares that argument as a long.
extern const char g_00797f60[];
// HYPOTHESIS: the kind of map object the last ship checked was in, and the time before which
// no further terrain warning is shown.
extern int g_008e1034;
extern double g_008e1038;
void fn_004cbd87(const char* spec, int index, tString& result);

// HYPOTHESIS: applies the terrain of the ship's map cell: asteroids and dust, the map's edge
// and ion storms.
// FUNCTION: STARFLEETOP 0x00422a36
void tEntityControlShip::fn_00422a36()
{
    tEntity *ship = m_04;
    if (!gEntityMgr_008e1060.fn_004235fa(ship->fID))
        return;
    const tMapObjectType &object = g_0090b734->mGetMapData(((tObject_0042496f *)ship)->fn_00422cba());
    switch (object.fObjectType) {
    // MATCH-ONLY: the original tests these three kinds one by one and does nothing for them, so
    // each case held code of its own that the compiler dropped; what it said is not known.
    case kObjectEmptySpace: {
        long subType = object.fSubType;
        break;
    }
    case kObjectSun: {
        long subType = object.fSubType;
        break;
    }
    case kObjectPlanet: {
        long subType = object.fSubType;
        break;
    }
    case kObjectAsteroid:
    case kObjectDustCloud: {
        double now = g_0090bef0;
        if (g_008e1034 != kObjectDustCloud && g_008e1038 < now) {
            tID id = ship->fID;
            if (((tObject_00525081 *)&gEntityMgr_008e1060)->fn_00525081() == id) {
                g_008e1038 = now + 1.0;
                g_0096908c->vfunction7("...", (long)g_00797f60);
                tString text;
                fn_004cbd87("DustCldWarning", 0, text);
                g_0096908c->vfunction8(text.mWideStr(), (long)g_00797f60);
            }
        }
        fn_00422d13(object.fSubType);
        break;
    }
    case kObjectOffMapEdge:
        if (((vfunction33_result *)ship)->fn_0041021f()) {
            tAICaptain *captain = (tAICaptain *)g_p0090bed4->fn_005235c8((fn_004e2b02_ship_type *)ship);
            if (captain) {
                tShipCommand *command = (tShipCommand *)captain->fn_0051e32e();
                if (command && command->field_4 == 0xb) {
                    ((tEntityShip *)ship)->fn_004102d9(4, 0, 0, 0, 0);
                    fn_00422cd3();
                }
            }
        } else {
            ((tEntityShip *)ship)->fn_004102d9(4, 0, 0, 0, 0);
            fn_00422cd3();
            ship->fn_00410466(kTrue);
        }
        break;
    case kObjectIonStorm: {
        double now = g_0090bef0;
        // The original compares with the dust cloud here too, not with the ion storm.
        if (g_008e1034 != kObjectDustCloud && g_008e1038 < now) {
            tID id = ship->fID;
            if (((tObject_00525081 *)&gEntityMgr_008e1060)->fn_00525081() == id) {
                g_008e1038 = now + 1.0;
                g_0096908c->vfunction7("...", (long)g_00797f60);
                tString text;
                fn_004cbd87("IonStormWarning", 0, text);
                g_0096908c->vfunction8(text.mWideStr(), (long)g_00797f60);
            }
        }
        fn_00422e11(5);
        break;
    }
    }
    g_008e1034 = object.fObjectType;
    fn_00422cbe();
}

// FUNCTION: STARFLEETOP 0x00422cbe
void tEntityControlShip::fn_00422cbe()
{
    if (m_04 != 0)
        gEntityMgr_008e1060.mMakeContectWithAnyPhysicalObject(m_04->fID);
}

#include "unsorted/tNetMsg_kWarpOut.h"
#include "unsorted/tNetControl.h"
// FUNCTION: STARFLEETOP 0x00422cd3
void tEntityControlShip::fn_00422cd3()
{
    tEntity *ship = m_04;
    tID id = ship->fID;
    tNetMsg_kWarpOut msg;
    gNetControl.mQueueMsg(&msg, 0x38, id, 0.0);
    if (ship != 0)
        ((tEntityShip *)ship)->fn_00419e4a(0x17);
}

#include "unsorted/tNetMsg_kCorrectPos.h"
#include "unsorted/fn_0090be9c_type.h"
// HYPOTHESIS: queues a kCorrectPos message with the ship's position and rates every three to six
// seconds (the clock counts microseconds), at a random moment in that span.
// FUNCTION: STARFLEETOP 0x00422edb
void tEntityControlShip::fn_00422edb()
{
    // MATCH-ONLY: volatile keeps the store of the time after the copy of this; a plain local is
    // stored two instructions earlier. What the original wrote here is not known.
    volatile double now = g_00c7c148;
    if (m_10 < 0.0)
        m_10 = g_0090be9c->fn_004105b4() * 3000000.0f + now + 3000000.0;
    tEntityShip *ship = (tEntityShip *)m_04;
    tID id = ship->fID;
    if (gEntityMgr_008e1060.fn_004235fa(id) && g_00c7c148 > m_10 && gObject_0090bed8.m_08 > 0.0f) {
        m_10 = -1.0;
        tNetMsg_kCorrectPos msg;
        msg.field_4 = ship->fCurrPos;
        msg.field_10 = m_4a;
        msg.field_12 = m_4c;
        msg.field_14 = m_4e;
        msg.field_18 = ship->fn_inline_8b0();
        msg.field_1c = ship->vfunction65();
        msg.field_20 = ship->fn_inline_8ac();
        msg.field_24 = ship->fn_inline_8a0();
        msg.field_28 = ship->fn_inline_8a4();
        msg.field_2c = ship->fn_inline_8b8();
        msg.field_30 = ship->fn_inline_8b4();
        gNetControl.mQueueMsg(&msg, 4, id, -1.0);
    }
}

// FUNCTION: STARFLEETOP 0x00422ff8
short tEntityControlShip::fn_00422ff8()
{
    tObject_0042310b_entry *entry = m_50.m_00;
    if (entry != 0) {
        int type = entry->m_00;
        if (type == 0)
            return entry->m_14;
        if (type != 1) {
            if (type == 2 || type == 3)
                return entry->m_14;
        }
        return fn_00422157(entry);
    }
    return m_48;
}

// FUNCTION: STARFLEETOP 0x0042305e
void tEntityControlShip::fn_0042305e(tPoint3 &point, bool &valid)
{
    tPoint3 result(0.0f, 0.0f, 0.0f);
    tObject_0042310b_entry *entry = m_50.m_00;
    if (entry != 0) {
        result = entry->m_08;
        valid = true;
    }
    else
        valid = false;
    point = result;
}

// FUNCTION: STARFLEETOP 0x004230ab
int tEntityControlShip::fn_004230ab()
{
    tObject_0042310b_entry *entry = m_50.m_00;
    if (entry != 0)
        return entry->m_00;
    return -1;
}
