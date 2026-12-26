// Unit:      unsorted/tIndividualShipSystem.cpp
// Functions: 0x004533e2 to 0x00453b5c, 37 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"

extern tEntity *g_008e1090[];
extern tEntityMgr g_008e1060;
// HYPOTHESIS: the next free value for the dword at +0x20 of any ship system.
extern int g_0090b518;
// HYPOTHESIS: a float global at 0x0090b564, set to 1/128 by every ship system constructed.
extern float g_0090b564;

// FUNCTION: STARFLEETOP 0x004533e2
tIndividualShipSystem::tIndividualShipSystem()
{
    field_0c = -1;
    // HYPOTHESIS: +0x34 holds a float here, though slot 68 stores an int into it.
    field_34 = 0.0f;
    field_38 = 0.0f;
    field_45 = true;
    field_3c = 0.0f;
    field_30 = 0;
    field_10 = 0;
    field_40 = 0.0f;
    field_14 = 0;
    field_1c = 10;
    g_0090b518++;
    field_20 = g_0090b518;
    field_24 = 0;
    field_28 = 0;
    field_2c = 0;
    g_0090b564 = 0.0078125f;
    field_18 = 0;
    field_48 = 0.0;
    field_46 = false;
    // HYPOTHESIS: +0x44 is a byte holding a count, though slots 82 and 83 treat it as a bool.
    *(char*)&field_44 = 5;
    field_50 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00453455
// FUNCTION: STARFLEETOP 0x00453471
tIndividualShipSystem::~tIndividualShipSystem()
{
    if (field_24)
    {
        field_24->vfunction24();
        delete field_24;
        field_24 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x004534bc
tIndividualShipSystem* tIndividualShipSystem::vfunction44(int param_1)
{
    if (field_20 == param_1)
    {
        return this;
    }
    if (field_24)
    {
        for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
        {
            tIndividualShipSystem* pFound = pSystem->vfunction44(param_1);
            if (pFound)
            {
                return pFound;
            }
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00453502
void tIndividualShipSystem::vfunction47(int value)
{
    int level = field_10 + value;
    if (level < 0)
    {
        level = 0;
        value = -field_10;
    }
    else if (level > field_14)
    {
        level = field_14;
        value = level - field_10;
    }
    vfunction81();
    field_10 = level;
    // HYPOTHESIS: field_28 holds the parent system (see vfunction81), which takes the applied change.
    if (field_28 != 0)
    {
        ((tIndividualShipSystem*)field_28)->vfunction47(value);
    }
}

// FUNCTION: STARFLEETOP 0x0045354d
void tIndividualShipSystem::vfunction48(int param_1)
{
    int level = field_10 - param_1;
    if (level < 0)
    {
        level = 0;
        param_1 = -field_10;
    }
    else if (level > field_14)
    {
        level = field_14;
        param_1 = level - field_10;
    }
    field_10 = level;
    vfunction81();
    if (field_28 != 0)
    {
        ((tIndividualShipSystem*)field_28)->vfunction48(param_1);
    }
}

// FUNCTION: STARFLEETOP 0x00453595
void tIndividualShipSystem::vfunction49(int value)
{
    int level = field_14 + value;
    if (level < 0)
    {
        level = 0;
        value = -field_14;
    }
    field_14 = level;
    if (field_28 != 0)
    {
        ((tIndividualShipSystem*)field_28)->vfunction49(value);
    }
    if (field_10 > field_14)
    {
        vfunction48(field_10 - field_14);
    }
}

// FUNCTION: STARFLEETOP 0x004535da
void tIndividualShipSystem::vfunction50(int param_1)
{
    int level = field_14 - param_1;
    if (level < 0)
    {
        level = 0;
        param_1 = -field_14;
    }
    field_14 = level;
    if (field_28 != 0)
    {
        ((tIndividualShipSystem*)field_28)->vfunction49(param_1);
    }
    if (field_10 > field_14)
    {
        vfunction48(field_10 - field_14);
    }
}

// FUNCTION: STARFLEETOP 0x0045361e
void tIndividualShipSystem::vfunction51()
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction48(0x40);
    }
}

// FUNCTION: STARFLEETOP 0x00453645
void tIndividualShipSystem::vfunction52()
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction47(0x40);
    }
}

// FUNCTION: STARFLEETOP 0x0045366c
void tIndividualShipSystem::vfunction53(int param_1)
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction48(param_1 << 6);
    }
}

// FUNCTION: STARFLEETOP 0x0045369b
void tIndividualShipSystem::vfunction54(int param_1)
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction47(param_1 << 6);
    }
}

// FUNCTION: STARFLEETOP 0x004536ca
vfunction33_result* tIndividualShipSystem::vfunction33()
{
    if (!field_2c)
    {
        return 0;
    }
    return field_2c->vfunction108();
}

// HYPOTHESIS: the object slot 107 of the owner returns is the one entity.h declares as
// tObject_0042496f, whose offset 0x2c returns an entity ID.
// FUNCTION: STARFLEETOP 0x004536dc
tEntity* tIndividualShipSystem::vfunction34()
{
    if (field_2c && field_2c->vfunction108())
    {
        int id = ((tObject_0042496f*)field_2c->vfunction108())->vfunction12();
        return (id < 0 || id >= 0x4000) ? 0 : g_008e1090[id];
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x0045371c
int tIndividualShipSystem::fn_0045371c()
{
	vfunction33_result *result = vfunction33();
	if( !result )
		return -1;
	return result->field_1c;
}

// FUNCTION: STARFLEETOP 0x00453730
int tIndividualShipSystem::vfunction38()
{
    tEntity* entity = vfunction34();
    if (!entity)
    {
        return -1;
    }
    return entity->fID;
}

// FUNCTION: STARFLEETOP 0x00453744
bool tIndividualShipSystem::vfunction35()
{
    if (!field_2c)
    {
        return false;
    }
    if (!field_2c->vfunction108())
    {
        return false;
    }
    int id = field_2c->vfunction108()->field_1c;
    return gObject_008e1060.fn_00525081() == id;
}

// FUNCTION: STARFLEETOP 0x0045377f
unsigned char tIndividualShipSystem::vfunction36()
{
    if (!field_2c)
    {
        return 0;
    }
    if (!field_2c->vfunction108())
    {
        return 0;
    }
    return g_008e1060.fn_004235fa(field_2c->vfunction108()->field_1c);
}

// FUNCTION: STARFLEETOP 0x004537b3
void tIndividualShipSystem::vfunction62()
{
    if (field_45 != true)
    {
        vfunction81();
    }
    field_45 = true;
}

// FUNCTION: STARFLEETOP 0x004537ca
void tIndividualShipSystem::vfunction63()
{
    if (field_45 != false)
    {
        vfunction81();
    }
    field_45 = false;
    field_3c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004537e6
float tIndividualShipSystem::vfunction70()
{
    if (!vfunction46())
    {
        if (vfunction64() == true)
        {
            return field_34;
        }
        return 0.0f;
    }
    float total = 0.0f;
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
    {
        if (pSystem->vfunction64() == true)
        {
            total += pSystem->vfunction70();
        }
    }
    // HYPOTHESIS: +0x34 holds a float, as in the constructor.
    field_34 = total;
    return total;
}

// FUNCTION: STARFLEETOP 0x0045385b
void tIndividualShipSystem::vfunction77(float param_1)
{
    if (!vfunction46())
    {
        vfunction55((int)(vfunction58() * param_1));
    }
    else
    {
        vfunction81();
        for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
        {
            pSystem->vfunction77(param_1);
        }
    }
}

// FUNCTION: STARFLEETOP 0x004538ca
void tIndividualShipSystem::vfunction78()
{
    if (!vfunction46())
    {
        vfunction55(vfunction58());
    }
    else
    {
        for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
        {
            pSystem->vfunction78();
        }
    }
}

// FUNCTION: STARFLEETOP 0x00453913
void tIndividualShipSystem::vfunction80()
{
    vfunction81();
    field_30 = 0;
    field_3c = 0.0f;
    field_40 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x0045392e
void tIndividualShipSystem::vfunction81()
{
    field_46 = true;
    // HYPOTHESIS: field_28 holds the parent system, as tShieldSystem's casts to tShieldGroup suggest.
    if (field_28 != 0)
    {
        ((tIndividualShipSystem*)field_28)->vfunction81();
    }
}

// FUNCTION: STARFLEETOP 0x00453942
float tIndividualShipSystem::vfunction72()
{
    if (!vfunction46())
    {
        if (vfunction64() == true)
        {
            return field_40;
        }
        return 0.0f;
    }
    float total = 0.0f;
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
    {
        if (pSystem->vfunction64() == true)
        {
            total += pSystem->vfunction72();
        }
    }
    field_40 = total;
    return total;
}

// FUNCTION: STARFLEETOP 0x004539b7
float tIndividualShipSystem::vfunction73(float param_1, float param_2)
{
    if (vfunction46() == true)
    {
        for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
        {
            pSystem->vfunction73(param_1, param_2);
        }
        return 0.0f;
    }
    if (field_45)
    {
        field_3c += param_1 * field_34 * param_2;
        if (field_3c > field_38)
        {
            field_3c = field_38;
        }
    }
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x00453a34
float tIndividualShipSystem::vfunction74(float param_1, float param_2)
{
    // MATCH-ONLY: both paths return the argument; only the test's compare survives in the original.
    if (vfunction46() == true)
    {
        return param_1;
    }
    return param_1;
}

// FUNCTION: STARFLEETOP 0x00453a45
float tIndividualShipSystem::vfunction76(float param_1, float param_2)
{
    if (vfunction46() == true)
    {
        for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
        {
            param_1 = pSystem->vfunction76(param_1, param_2);
        }
        return param_1;
    }
    if (!vfunction64())
    {
        return param_1;
    }
    return param_1 > field_40 ? param_1 - field_40 : param_1;
}

// FUNCTION: STARFLEETOP 0x00453ab8
bool tIndividualShipSystem::vfunction25()
{
    if (field_0c >= 0 && field_0c <= 0x1e)
    {
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00453aca
bool tIndividualShipSystem::vfunction26()
{
    if (field_0c >= 0 && field_0c <= 0x2b)
    {
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00453adc
bool tIndividualShipSystem::vfunction31()
{
    if (field_0c >= 0 && field_0c <= 0x1e && field_0c != 0xb && field_0c != 0x15 && field_0c != 0x17)
    {
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00453afd
bool tIndividualShipSystem::vfunction32()
{
    if ((field_0c >= 0x1f && field_0c <= 0x29) || field_0c == 0xb || field_0c == 0x15 || field_0c == 0x33
        || field_0c == 0x34 || field_0c == 0x35 || field_0c == 0x17)
    {
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00453b2e
bool tIndividualShipSystem::vfunction28()
{
    return field_0c == 0x15 ? true : false;
}

// FUNCTION: STARFLEETOP 0x00453b36
bool tIndividualShipSystem::vfunction27()
{
    if (field_0c >= 0x2c && field_0c <= 0x32)
    {
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00453b49
bool tIndividualShipSystem::vfunction29()
{
    if (field_0c >= 0x1f && field_0c <= 0x29)
    {
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00453b5c
bool tIndividualShipSystem::vfunction30()
{
    if (field_0c >= 0xd && field_0c <= 0x14)
    {
        return true;
    }
    return false;
}
