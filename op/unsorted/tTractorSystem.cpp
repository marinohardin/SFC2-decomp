//	tTractorSystem.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityAsteroid.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kTractorChangeMessage.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/fn_00454fc9_Object.h"
#include "unsorted/fn_00450af3_tree.h"	// MATCH-ONLY: the claimed assignment of the notifiees' set

// The exe's double at 0x00799728, also added by tRepairableShipSystem::vfunction95.
extern double g_00799728;
extern double g_0090bef0;
// HYPOTHESIS: a signed byte for each power setting, indexed by field_c4's value.
extern char g_008428f4[];

// HYPOTHESIS: a global tMatrix at 0x0090b568; its name is not known.
// FUNCTION: STARFLEETOP 0x004543c6
// FUNCTION: STARFLEETOP 0x004543d7
tMatrix g_0090b568;

// FUNCTION: STARFLEETOP 0x004543e9
float tTractorSystem::vfunction95()
{
    float result = field_60 + g_00799728;
    field_60 = 0.0f;
    field_74 = 0;
    field_58 = 0;
    field_5c = 0;
    return result;
}

// FUNCTION: STARFLEETOP 0x00454403
tTractorSystem::tTractorSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    // Both adjustments dispatch through the ship system's vftable.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_0c = 0x58;
    field_1c = 0x14;
    field_78 = 7;
    vfunction94(3, -1);
    field_18 = fn_00453c60("Tractor", 15000, 0);
    // MATCH-ONLY: the sum has its own variable; stored directly, it changes the instruction order
    // at field_a0's first call.
    double time = g_0090bef0 + 0.025f;
    field_130 = time;
    tMinMaxFloat* value = &field_e4;
    value->vfunction3(0.0f);
    field_124 = -1;
    field_108 = 0.0f;
    field_128 = 0;
    field_144 = -1;
    field_148 = -1;
    (&field_a0)->vfunction4(1.0f);
    (&field_a0)->vfunction5(0.0f);
    (&field_a0)->vfunction3(0.0f);
    field_c4 = 1;
    field_45 = false;
    field_3c = 0.0f;
    field_e0 = 1;
    field_50 = 0.0f;
    field_138 = 0;
    field_80 = false;
    field_13c = 0;
    field_140 = 0;
    field_48 = 0.0;
    field_14c = 1;
}

// FUNCTION: STARFLEETOP 0x004545cb
int tEntityAsteroid::vfunction18()
{
    return 3;
}

// FUNCTION: STARFLEETOP 0x004545cf
// FUNCTION: STARFLEETOP 0x004545eb
tTractorSystem::~tTractorSystem()
{
    vfunction63();
    field_108 = 0.0f;
    fn_004552cf(1);
    if (field_13c)
    {
        g_0084b47c->vfunction14(field_13c, fn_0045371c());
        field_13c = 0;
    }
}

// FUNCTION: STARFLEETOP 0x004546d8
void tTractorSystem::vfunction62()
{
    field_45 = true;
    fn_00454851();
}

// FUNCTION: STARFLEETOP 0x004546e1
void tTractorSystem::fn_004546e1()
{
    field_144 = -1;
    field_148 = -1;
}

// HYPOTHESIS: another ship's beam takes hold when it is stronger than the present one; a weaker
// one is told to go off.
// FUNCTION: STARFLEETOP 0x004546f0
bool tTractorSystem::fn_004546f0(int aID, char aValue)
{
    if (field_144 > -1)
    {
        if (aID != field_144 && aValue > field_148)
        {
            fn_00454f0a();
            field_148 = aValue;
            field_144 = aID;
        }
        else if (aID != field_144 && aValue <= field_148)
        {
            tNetMsg_kTractorChangeMessage msg;
            msg.fID = vfunction37();
            msg.fOn = false;
            msg.fValue = false;
            msg.field_0xa = true;
            gNetControl.mQueueMsg(&msg, 0x11, aID, 0.0);
            return false;
        }
        else
        {
            field_144 = aID;
            field_148 = aValue;
        }
    }
    else
    {
        field_144 = aID;
        field_148 = aValue;
    }
    return true;
}

// FUNCTION: STARFLEETOP 0x004547a9
void tTractorSystem::vfunction63()
{
    if (field_128 == 1)
    {
        fn_00454eca();
        field_128 = 0;
        if (field_13c)
        {
            g_0084b47c->vfunction14(field_13c, vfunction37());
            field_13c = 0;
        }
    }
    field_124 = -1;
    field_45 = 0;
}

// FUNCTION: STARFLEETOP 0x00454803
void tTractorSystem::fn_00454803(int param_1)
{
    if (((tEntityShip *)vfunction33())->vfunction32() && param_1 == 0)
    {
        return;
    }
    if (param_1 != field_138)
    {
        bool flag = field_45;
        vfunction63();
        if (flag)
        {
            field_45 = true;
            field_3c = 0;
        }
    }
    field_138 = param_1;
}

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
extern const char g_0079e298[];
extern float g_00795bf0;

// FUNCTION: STARFLEETOP 0x00454851
void tTractorSystem::fn_00454851()
{
    field_124 = vfunction38();
}

// FUNCTION: STARFLEETOP 0x00454864
float tTractorSystem::vfunction72()
{
    int working = vfunction10();
    float result;
    if (field_45 && working > 0) {
        ((fn_00454fc9_Object*)this)->fn_00454fe1();
        result = g_008428f4[field_c4.m18] + field_108;
    } else {
        ((fn_00454fc9_Object*)this)->fn_00454fe1();
        result = field_108.m18;
    }
    return field_40 = result;
}

// FUNCTION: STARFLEETOP 0x004548b1
bool tTractorSystem::fn_004548b1()
{
    tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(vfunction38());
    if (entity)
    {
        if (!(entity->fClassification & 8) && entity->vfunction31() && (!field_2c || field_2c->vfunction43()))
        {
            if (entity->vfunction59() < 0)
            {
                return false;
            }
            if (field_45 == true)
            {
                g_0096908c->vfunction5("TractorWarn", 0, (long)g_0079e298, g_00795bf0);
            }
        }
        return true;
    }
    return false;
}

// HYPOTHESIS: at intervals, takes hold of the target when it is near enough, lets go of one that is
// gone, and lets go of the other ship's beam once this one has the power.
// FUNCTION: STARFLEETOP 0x00454930
void tTractorSystem::fn_00454930()
{
    fn_owner_slot79_result* other = field_2c->vfunction80();
    if ((other && g_0090bef0 < field_130) || !field_10 || !vfunction33() || fn_004548b1() || field_2c->vfunction44())
    {
        if (!field_2c->vfunction44() || other->fn_0043c4e2() < 0.25f)
            return;
    }
    if (((tEntityShip *)vfunction33())->field_ad4)
    {
        tSensorGroupSystem* sensors = (tSensorGroupSystem *)((tShipSystems *)((tEntityShip *)vfunction33())->field_ad4)->vfunction85();
        if (sensors)
        {
            if (!sensors->fn_0043eb5f(vfunction38()))
            {
                vfunction63();
                return;
            }
        }
        else
        {
            vfunction63();
            return;
        }
    }
    double now = g_0090bef0;
    field_130 = now + 0.025f;
    vfunction33();
    int target = vfunction38();
    if (field_45 && target != -1 && g_008428f4[field_c4.m18] <= field_3c && field_138 != 1 && !other->fn_0043c019())
    {
        if ((field_c4.m18 != field_e0 && field_124 == target) || field_128 != 1)
        {
            float distance = g_008e1060.mGetDistanceFromEntities(vfunction37(), target) * 0.1;
            if (distance < 1.0f)
                distance = 1.0f;
            if (distance < 2.5f)
            {
                field_128 = 1;
                if (field_13c)
                {
                    g_0084b47c->vfunction14(field_13c, vfunction37());
                    field_13c = 0;
                }
                field_13c = g_0084b47c->vfunction13(vfunction37());
                fn_00454851();
                fn_00454f5b();
                field_80 = false;
            }
        }
    }
    else if (target == -1 && field_138 != 1 && !g_008e1060.mFindID(field_124))
        vfunction63();

    if (field_128 == 1)
    {
        if (!field_45 || field_138 == 1 || other->fn_0043c019() || !g_008e1060.fn_0042496f(field_124))
            fn_00454eca();
        if (field_e0 + 1 <= field_c4.m18 && field_e0 + 1 < 5 && g_008428f4[field_e0 + 1] <= field_3c &&
            field_124 == vfunction38())
        {
            fn_00454f5b();
            field_80 = false;
        }
    }
    if (field_144 > -1 && vfunction10() && field_138 == 1 && g_008428f4[field_148] <= field_84)
        fn_00454f0a();
}

// FUNCTION: STARFLEETOP 0x00454c5c
float tTractorSystem::vfunction76(float param_1, float param_2)
{
    float left = param_1;
    float before = field_3c;
    tEntityShip* ship = (tEntityShip *)vfunction33();
    if (((tEntityShip *)vfunction33())->vfunction32() && field_138 == 0)
    {
        if (field_3c != 0.0f)
            field_3c = 0.0f;
    }
    if (g_00967af4->vfunction4())
    {
        if (field_3c != 0.0f)
            field_3c = 0.0f;
        return param_1;
    }
    if (field_45)
        left = param_1 - g_008428f4[field_c4.m18];
    if (left < 0.0f)
        vfunction63();
    if (field_45)
    {
        if (g_008428f4[field_c4] >= field_3c)
        {
            field_3c += param_2 * 4.0;
            float full = g_008428f4[field_c4];
            if (field_3c > full)
                field_3c = full;
        }
        else
            field_3c = g_008428f4[field_c4];
    }
    else if (field_3c != 0.0f)
        field_3c = 0.0f;

    if (field_108 < field_e4)
    {
        field_108 = field_108 + param_2 * 4.0;
        if (field_108 < field_e4)
            field_108 = field_e4;
    }
    else if (field_108 > field_e4)
    {
        field_108 = field_108 - param_2 * 4.0;
        if (field_108 > field_e4)
            field_108 = field_e4;
    }
    float rest = left - field_108;
    left = rest;
    if (rest < 0.0f)
    {
        field_108 = field_108 - rest;
        left = 0.0f;
    }
    fn_00454930();
    field_84 = get_3c();
    if (field_3c != before)
    {
        if (g_008428f4[field_c4.m18])
            (&field_a0)->vfunction3(field_3c / g_008428f4[field_c4.m18]);
        else
            (&field_a0)->vfunction3(0.0f);
    }
    return left;
}
