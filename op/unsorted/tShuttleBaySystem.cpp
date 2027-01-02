// Unit:      unsorted/tShuttleBaySystem.cpp
// Functions of tShuttleBaySystem (0x0044e236 to 0x0044f16f); original file unknown.
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_00439afa_Object.h"
#include "unsorted/fn_0040a621_List.h"

extern fn_0040a621_List g_008949a0;

// MATCH-ONLY: as in tBatterySystem's unit, the constructor below has tValueBase's constructor
// expanded inline and calls tNotifier's (0x004365cd) out of line; unsorted/tValueBase.h
// declares it out of line, so it is defined inline in this unit.
inline tValueBase::tValueBase()
{
}

// FUNCTION: STARFLEETOP 0x0044e236
tShuttleBaySystem::tShuttleBaySystem(int param_1, int param_2, fn_004364b6_param3* param_3, int param_4)
{
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_7c = 0;
    // HYPOTHESIS: dispatched through the vftable, as in tCloakSystem's constructor.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3->field_8 - field_14);
    system->vfunction47(param_3->field_4 - field_10);
    field_0c = 0x40;
    field_1c = 20;
    field_78 = 12;
    vfunction94(2, -1);
    field_18 = fn_00453c60("ShuttleBay", 10000, 0);
    field_a0 = 0;
    field_c4 = 2;
    tMinMaxFloat* value = &field_3b8;
    value->vfunction4(1.0f);
    value->vfunction5(0.0f);
    value->vfunction3(0.0f);
    value = &field_3dc;
    value->vfunction4(1.0f);
    value->vfunction5(0.0f);
    value->vfunction3(0.0f);
    value = &field_400;
    value->vfunction4(1.0f);
    value->vfunction5(0.0f);
    value->vfunction3(0.0f);
    value = &field_424;
    value->vfunction4(1.0f);
    value->vfunction5(0.0f);
    value->vfunction3(0.0f);
    field_4c8 = -1;
    field_e8 = 0;
    field_f4 = 0;
    field_104 = 0;
    field_4d8 = fn_00453c60("ScatterPack", 0, 0);
    field_4dc = fn_00453c60("Suicide", 0, 0);
    field_4e0 = fn_00453c60("Shuttle", 0, 0);
    field_4e4 = fn_00453c60("WildWeasel", 0, 0);
    field_9c = 1;
    field_4d4 = false;
    vfunction100();
    for (int i = 0; i < 32; i++)
    {
        field_328[i] = -1;
        field_1c8[i] = -1;
        field_248[i] = 0;
    }
    field_4cc = 2;
    field_50 = 0.0f;
    field_48 = 0.0;
}

// FUNCTION: STARFLEETOP 0x0044e554
tValue<long>* tShuttleBaySystem::vfunction102()
{
    return &field_a0;
}

// FUNCTION: STARFLEETOP 0x0044e55b
tValue<long>* tShuttleBaySystem::vfunction103()
{
    return &field_c4;
}

// FUNCTION: STARFLEETOP 0x0044e562
int tShuttleBaySystem::vfunction104()
{
    return field_a0;
}

// FUNCTION: STARFLEETOP 0x0044e569
int tShuttleBaySystem::vfunction105()
{
    return field_bc;
}

// FUNCTION: STARFLEETOP 0x0044e570
int tShuttleBaySystem::vfunction106()
{
    return field_c0;
}

// FUNCTION: STARFLEETOP 0x0044e577
int tShuttleBaySystem::vfunction107()
{
    return field_c4;
}

// FUNCTION: STARFLEETOP 0x0044e57e
int tShuttleBaySystem::vfunction108()
{
    return field_e8;
}

// FUNCTION: STARFLEETOP 0x0044e585
int tShuttleBaySystem::vfunction109()
{
    return field_f4;
}

// FUNCTION: STARFLEETOP 0x0044e58c
int tShuttleBaySystem::vfunction110(int param_1)
{
    return field_2c8[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e59a
void tShuttleBaySystem::vfunction111(int param_1, int param_2)
{
    field_2c8[param_1] = param_2;
}

// FUNCTION: STARFLEETOP 0x0044e5ac
int tShuttleBaySystem::vfunction116(int param_1)
{
    return field_138[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e5ba
int tShuttleBaySystem::vfunction117(int param_1)
{
    return field_248[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e5c8
void tShuttleBaySystem::vfunction126(int param_1)
{
    field_104 = param_1;
}

// FUNCTION: STARFLEETOP 0x0044e5d5
int tShuttleBaySystem::vfunction127()
{
    return field_104;
}

// FUNCTION: STARFLEETOP 0x0044e5dc
void tShuttleBaySystem::vfunction128(long param_1)
{
    field_c4 = param_1;
}

// FUNCTION: STARFLEETOP 0x0044e5f5
void tShuttleBaySystem::vfunction129(int param_1)
{
    field_e8 = param_1;
}

// FUNCTION: STARFLEETOP 0x0044e602
void tShuttleBaySystem::vfunction130(int param_1)
{
    field_f4 = param_1;
}

// FUNCTION: STARFLEETOP 0x0044e60f
void tShuttleBaySystem::vfunction131(int param_1, int param_2)
{
    field_108[param_1] = param_2;
}

// FUNCTION: STARFLEETOP 0x0044e621
void tShuttleBaySystem::vfunction132(int param_1, int param_2)
{
    field_118[param_1] = param_2;
}

// FUNCTION: STARFLEETOP 0x0044e633
void tShuttleBaySystem::vfunction133(int param_1, int param_2)
{
    field_128[param_1] = param_2;
}

// FUNCTION: STARFLEETOP 0x0044e645
int tShuttleBaySystem::vfunction134(int param_1)
{
    return field_108[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e653
int tShuttleBaySystem::vfunction135(int param_1)
{
    return field_118[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e661
int tShuttleBaySystem::vfunction136(int param_1)
{
    return field_128[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e66f
// FUNCTION: STARFLEETOP 0x0044e844
tShuttleBaySystem::~tShuttleBaySystem()
{
    int i;
    for (i = 0; i < 32; i++)
    {
        fn_004e2b02_ship_type* ship = gObject_008e1060.fn_0042496f(field_1c8[i]);
        if (ship)
            ship->vfunction69(0);
    }
    for (i = 0; i < 4; i++)
    {
        fn_004e2b02_ship_type* ship = gObject_008e1060.fn_0042496f(field_3a8[i]);
        if (ship)
            ship->vfunction69(0);
    }
    std::list<tObject_0044e844_item*>::iterator it = field_4f0.begin();
    while (it != field_4f0.end())
    {
        std::list<tObject_0044e844_item*>::iterator cur = it++;
        delete *cur;
        field_4f0.erase(cur);
    }
}

// FUNCTION: STARFLEETOP 0x0044e68b
std::string tShuttleBaySystem::vfunction112(short param_1)
{
    return field_2d8[param_1];
}

// FUNCTION: STARFLEETOP 0x0044e6cb
void tShuttleBaySystem::vfunction113(short param_1, std::string param_2)
{
    field_2d8[param_1] = param_2;
    vfunction100();
}

// FUNCTION: STARFLEETOP 0x0044e722
void tShuttleBaySystem::vfunction100()
{
    for (int i = 0; i < 4; i++)
    {
        field_138[i] = 0;
        field_318[i] = -1;
        int total = ((tEntityShip*)field_2c->vfunction108())->field_ad0;
        field_4fc = (int)(total * 0.5f);
        std::string name = vfunction112(i);
        tShipSpecs specs;
        bool found = g_008949a0.dc_FindShipSpecs(name.c_str(), &specs);
        if (found)
        {
            if (specs.m_628 != 0)
            {
                int ratio = specs.m_5dc / specs.m_628;
                if (ratio < 10)
                    field_2c8[i] = 1;
                else if (ratio < 13)
                    field_2c8[i] = 2;
                else if (ratio < 15)
                    field_2c8[i] = 3;
                else
                    field_2c8[i] = 4;
            }
        }
        else
        {
            field_108[i] = 0;
            field_118[i] = 0;
            field_128[i] = 0;
        }
    }
}

// FUNCTION: STARFLEETOP 0x0044e9d8
void tShuttleBaySystem::vfunction123(long param_1)
{
    field_a0 = param_1;
    for (int i = 0; i < 32; i++)
    {
        field_1c8[i] = -1;
        field_248[i] = 0;
        field_148[i] = i < field_a0;
    }
}

// FUNCTION: STARFLEETOP 0x0044ea1e
void tShuttleBaySystem::vfunction124(int param_1)
{
    field_bc = param_1;
}

// FUNCTION: STARFLEETOP 0x0044ea2b
void tShuttleBaySystem::vfunction125(int param_1)
{
    field_c0 = param_1;
}

// FUNCTION: STARFLEETOP 0x0044ea38
int tShuttleBaySystem::vfunction17()
{
    int value = tIndividualShipSystem::vfunction17();
    return field_4e0 * field_a0 + field_4e4 * field_c4 + value
        + field_4dc * field_f4 + field_4d8 * field_e8;
}

// HYPOTHESIS: a float constant at 0x00797058, a fraction the counts are scaled by.
extern float g_00797058;

// MATCH-ONLY: the list's count by reference. size() returns it by value, and with the new expression
// in 0x0044ea7e VC6 then loads it into a register; the original compares it in memory.
class fn_0044ea7e_list : public std::list<int>
{
public:
    size_type& count() { return _Size; }
};

// HYPOTHESIS: one block is out of place: the original writes the store of 0 for a missing slot 86
// result after the call of fn_0044fb1f, with a jump back, and this build writes it before the test
// of info. Tried for that arm without effect: both orders, a ternary, a goto in either direction, a
// switch, a while, a for, a do block left by break or continue, and the code after it written twice.
// FUNCTION: STARFLEETOP 0x0044ea7e
void tShuttleBaySystem::fn_0044ea7e()
{
    std::list<int>::iterator it;
    for (it = field_80.begin(); it != field_80.end(); ++it)
    {
        if (((tEntityMgr*)&gObject_008e1060)->fn_0042496f(*it))
            it = field_80.erase(it);
    }
    if (((fn_0044ea7e_list*)&field_80)->count() > 0)
        return;
    vfunction33_result* owner = field_2c->vfunction108();
    int ownerID = owner->field_1c;
    int i;
    for (i = 0; i < 4; i++)
    {
        if (field_3a8[i] != -1)
        {
            // MATCH-ONLY: a block left by break: VC6 then writes the arm of the missing ship and the
            // one that hands the ship over after the call of fn_0044fb1f, as the original has them.
            do
            {
                fn_004e2b02_ship_type* ship =
                    (fn_004e2b02_ship_type*)((tEntityMgr*)&gObject_008e1060)->fn_0042496f(field_3a8[i]);
                if (!ship)
                {
                    field_3a8[i] = -1;
                    field_138[i] = 0;
                    break;
                }
                fn_00439afa_Object* info = new fn_00439afa_Object(ship);
                fn_004e2b02_ad4_slot86_result* bay = ship->field_ad4->vfunction87();
                if (bay)
                    field_138[i] = bay->vfunction10();
                else
                    field_138[i] = 0;
                if (!(info && (ship->vfunction24() < g_00797058
                        || ship->field_ad4->vfunction87()->vfunction10() < info->field_10 * g_00797058)
                    && !owner->field_5d))
                {
                    if (ship->field_ad4->vfunction165() != ownerID)
                    {
                        ship->field_ad4->vfunction166(ownerID);
                        vfunction120(i, field_4cc);
                    }
                    break;
                }
                fn_0044fb1f(i, 4);
            } while (0);
        }
    }
    for (i = 0; i < 32; i++)
    {
        if (field_1c8[i] > 0)
        {
            fn_004e2b02_ship_type* ship =
                (fn_004e2b02_ship_type*)((tEntityMgr*)&gObject_008e1060)->fn_0042496f(field_1c8[i]);
            if (!ship)
            {
                field_1c8[i] = -1;
                field_248[i] = 0;
            }
            else if (ship->field_ad4->vfunction165() != ownerID)
            {
                ship->field_ad4->vfunction166(ownerID);
                vfunction121(i, field_4cc);
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x0044ec9a
void tShuttleBaySystem::fn_0044ec9a(float param_1)
{
    std::vector<tObject_0044ec9a_item*>::iterator it = field_8c.begin();
    while (it != field_8c.end())
    {
        (*it)->field_4 += param_1;
        if ((*it)->field_4 > (*it)->field_0)
            (*it)->field_4 = (*it)->field_0;
        (*it)->field_c += param_1;
        if ((*it)->field_c > (*it)->field_8)
            (*it)->field_c = (*it)->field_8;
        if ((*it)->field_4 == (*it)->field_0 && (*it)->field_c == (*it)->field_8)
        {
            for (int i = 0; i < 4; i++)
            {
                if (field_108[i] <= 0 && field_3a8[i] <= 0 && field_2d8[i].size() != 0
                    && field_2d8[i].find((*it)->field_18) != std::string::npos)
                {
                    field_108[i] = (*it)->field_14;
                    break;
                }
            }
            delete *it;
            it = field_8c.erase(it);
        }
        else
            ++it;
    }
}

// FUNCTION: STARFLEETOP 0x0044edbd
tObject_0044ec9a_item::~tObject_0044ec9a_item()
{
}

// FUNCTION: STARFLEETOP 0x0044edc8
void tShuttleBaySystem::vfunction39(float param_1)
{
    tRepairableShipSystem::vfunction39(param_1);
    if (field_4d4 && vfunction10() > 0)
        fn_004507b2();
    field_50 += param_1;
    double now = g_00c7c148;
    if (now - field_48 < 100000.0 && param_1 < 1.0f)
        return;
    fn_0090be9c_type* source = g_0090be9c;
    field_48 = (double)source->vfunction7() / (double)source->field_20 * 100000.0 + now;
    param_1 = field_50;
    field_50 = 0.0f;
    fn_0044ea7e();
    fn_0044ec9a(param_1);
    int total = vfunction58();
    if (total != 0 && vfunction10() > 0)
    {
        int count = (int)((float)field_10 / total * field_9c);
        if (count < 1)
            count = 1;
        if (count > 0)
        {
            tMinMaxFloat* value = &field_3b8;
            value->vfunction3(param_1 + value->m18);
            if (count > 1)
            {
                value = &field_3dc;
                value->vfunction3(param_1 + value->m18);
                if (count > 2)
                {
                    value = &field_400;
                    value->vfunction3(param_1 + value->m18);
                    if (count > 3)
                    {
                        value = &field_424;
                        value->vfunction3(param_1 + value->m18);
                    }
                    else
                        field_424.vfunction3(0.0f);
                }
                else
                {
                    field_400.vfunction3(0.0f);
                    field_424.vfunction3(0.0f);
                }
            }
            else
            {
                field_3dc.vfunction3(0.0f);
                field_400.vfunction3(0.0f);
                field_424.vfunction3(0.0f);
            }
        }
        else
        {
            field_3b8.vfunction3(0.0f);
            field_3dc.vfunction3(0.0f);
            field_400.vfunction3(0.0f);
            field_424.vfunction3(0.0f);
        }
    }
    else
    {
        field_3b8.vfunction3(0.0f);
        field_3dc.vfunction3(0.0f);
        field_400.vfunction3(0.0f);
        field_424.vfunction3(0.0f);
    }
    fn_0044f17d(0);
    fn_0044f222(0);
    fn_0044ff32();
    fn_0044f071(param_1);
}

// HYPOTHESIS: the float constant 0.5 at 0x007959c8.
extern float g_007959c8;

// FUNCTION: STARFLEETOP 0x0044efae
float tShuttleBaySystem::vfunction72()
{
    float sum = 0.0f;
    for (std::list<tObject_0044e844_item*>::iterator it = field_4f0.begin(); it != field_4f0.end(); ++it)
    {
        if (vfunction35() && !(*it)->vfunction7())
            sum += (*it)->vfunction2();
    }
    return field_c4 * g_007959c8 + sum;
}

// FUNCTION: STARFLEETOP 0x0044f00c
float tShuttleBaySystem::vfunction76(float param_1, int param_2)
{
    float sum = 0.0f;
    for (std::list<tObject_0044e844_item*>::iterator it = field_4f0.begin(); it != field_4f0.end(); ++it)
    {
        if (vfunction35() && !(*it)->vfunction7())
            sum += (*it)->vfunction2();
    }
    return param_1 - sum - field_c4 * g_007959c8;
}

// FUNCTION: STARFLEETOP 0x0044f071
void tShuttleBaySystem::fn_0044f071(float param_1)
{
    std::list<tObject_0044e844_item*>::iterator it = field_4f0.begin();
    while (it != field_4f0.end())
    {
        short state = (*it)->vfunction6(param_1);
        int kind = (*it)->vfunction8();
        if (state == 100)
        {
            delete *it;
            it = field_4f0.erase(it);
            if (vfunction35())
            {
                int message = -1;
                switch (kind)
                {
                case 1:
                    g_0084b47c->vfunction7(0x7e, -1);
                    message = 3;
                    break;
                case 2:
                    g_0084b47c->vfunction7(0x7e, -1);
                    message = 4;
                    break;
                case 3:
                    g_0084b47c->vfunction7(0x7e, -1);
                    message = 2;
                    break;
                case 4:
                    g_0084b47c->vfunction7(0x7e, -1);
                    message = 5;
                    break;
                }
                g_p0096d5d8->fn_00510a85(message);
            }
        }
        else
            ++it;
    }
}

// FUNCTION: STARFLEETOP 0x0044f161
int tShuttleBaySystem::vfunction114(int param_1)
{
    return field_3a8[param_1];
}

// FUNCTION: STARFLEETOP 0x0044f16f
int tShuttleBaySystem::vfunction115(int param_1)
{
    return field_1c8[param_1];
}

// FUNCTION: STARFLEETOP 0x0044fac1
void tShuttleBaySystem::vfunction121(int param_1, int param_2)
{
    fn_0044fd2b(param_1, param_2);
}

// FUNCTION: STARFLEETOP 0x0044fad1
int tShuttleBaySystem::vfunction122(int param_1)
{
    return -1;
}

// FUNCTION: STARFLEETOP 0x0045092a
void tShuttleBaySystem::vfunction137(int param_1)
{
    // HYPOTHESIS: the list at +0x4f0 holds ints here; the header declares it with item pointers.
    std::list<int>* list = (std::list<int>*)&field_4f0;
    list->push_back(param_1);
}

// FUNCTION: STARFLEETOP 0x0045094c
int tShuttleBaySystem::vfunction138(unsigned short param_1)
{
    // HYPOTHESIS: the list at +0x4f0 holds ints here, as in vfunction137.
    std::list<int>* list = (std::list<int>*)&field_4f0;
    std::list<int>::iterator it = list->begin();
    while (it != list->end())
    {
        if (param_1 == 0)
            break;
        ++it;
        param_1--;
    }
    if (it == list->end())
        return 0;
    return *it;
}

// FUNCTION: STARFLEETOP 0x0045097a
int tShuttleBaySystem::vfunction139(unsigned short param_1)
{
    std::vector<tObject_0044ec9a_item*>::iterator it = field_8c.begin();
    while (it != field_8c.end())
    {
        if (param_1 == 0)
            break;
        ++it;
        param_1 += 0xffff;
    }
    if (it == field_8c.end())
        return 0;
    return (int)*it;
}
