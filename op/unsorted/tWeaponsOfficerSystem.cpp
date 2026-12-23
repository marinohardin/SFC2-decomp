// Unit:      unsorted/tWeaponsOfficerSystem.cpp
// Functions: 0x0043ccf9 to 0x0043d064, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tObfuscatedNumber.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tScrollText_Base.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: only what 0x0043ccf9, 0x0043ce89, 0x0043d046 and 0x0043d064 need. The vftable's (0x0079bdfc)
// override 0x0043d007 is not declared; the member names and types are guesses.
class tWeaponsOfficerSystem : public tOfficerSystem
{
public:
    // body at 0x0043ccf9 (ret 0x10)
    tWeaponsOfficerSystem(fn_owner_type* param_1, tIndividualShipSystem* param_2, const tShipSystemEntry* param_3, int param_4);
    // body at 0x0043ce16; scalar deleting destructor 0x0043cdfa.
    virtual ~tWeaponsOfficerSystem();
    void fn_0043ce89(bool param_1);
    void fn_0043d046();
    // vftable slot 75 (body at 0x0043d064)
    virtual float vfunction76(float param_1, float param_2);
    // HYPOTHESIS: lays the mine; the flag says which kind (field_fa or field_f9).
    void fn_0043d1da(bool param_1);

    float field_b0;
    tMinMaxFloat field_b4;
    tValue<long> field_d8;
    // HYPOTHESIS: the place; the constructor of this member touches only the key.
    tObfuscatedNumber field_f4;
    bool field_f8;
    bool field_f9;
    bool field_fa;
    char pad_fb[0x104 - 0xfb];
    bool field_104;
    bool field_105;
};

extern float g_00795620;

// FUNCTION: STARFLEETOP 0x0043ccf9
tWeaponsOfficerSystem::tWeaponsOfficerSystem(fn_owner_type* param_1, tIndividualShipSystem* param_2, const tShipSystemEntry* param_3, int param_4)
    : tOfficerSystem(param_1, param_2, param_3, param_4), field_104(false)
{
    vfunction33_result* owner = vfunction33();
    if (owner && owner->field_86c == 2 && owner->field_874 != 1)
        field_104 = true;

    tMinMaxFloat* value = &field_b4;
    value->vfunction5(0.0f);
    value->vfunction4(1.0f);
    value->vfunction3(g_00795620);

    field_f8 = false;
    field_f9 = false;
    field_fa = false;
    field_105 = true;
    field_b0 = 0.0f;
}

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079b098[];
extern float g_00795bf0;

// HYPOTHESIS: the symbol table gives this address no class. It calls 0x0043d046 on its own object
// and uses this class's members, so it is placed here. It asks for a mine to be laid (field_fa
// for one kind, field_f9 for the other, which needs a supply in field_d8), or tells the player
// why not.
// FUNCTION: STARFLEETOP 0x0043ce89
void tWeaponsOfficerSystem::fn_0043ce89(bool param_1)
{
    fn_owner_slot79_result* helm = field_2c->vfunction80();
    // The original builds this string and never uses it.
    tString text;

    if (field_f8 == true && !helm->fn_0043c019() && !g_00967af4->vfunction4())
    {
        field_b0 = 0.0f;
        if (param_1)
            field_fa = true;
        else if (field_d8.m18 > 0)
            field_f9 = true;
        fn_0043d046();
    }
    else if (field_d8.m18 <= 0)
    {
        if (field_2c)
        {
            int id = field_2c->vfunction108()->field_1c;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("MineStatus", 0, (long)g_0079b098, g_00795bf0);
        }
    }
    else if (field_f8 != true)
    {
        if (field_2c)
        {
            int id = field_2c->vfunction108()->field_1c;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("MineStatus", 1, (long)g_0079b098, g_00795bf0);
        }
    }
    else if (helm->fn_0043c019())
    {
        if (field_2c)
        {
            int id = field_2c->vfunction108()->field_1c;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("MineStatus", 2, (long)g_0079b098, g_00795bf0);
        }
    }
}

// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tWeaponsOfficerSystem, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043d046
void tWeaponsOfficerSystem::fn_0043d046()
{
    tMinMaxFloat *value = &field_b4;
    value->vfunction3(field_b0 * 2.0f);
}

// HYPOTHESIS: lays the mine asked for, counts up to the next one, and passes the owner's ID to
// the entity manager when the supply no longer agrees with its obfuscated copy.
// FUNCTION: STARFLEETOP 0x0043d064
float tWeaponsOfficerSystem::vfunction76(float param_1, float param_2)
{
    fn_owner_slot79_result* helm = field_2c->vfunction80();

    if (field_f8 == true && (field_f9 == true || field_fa == true) && !helm->fn_0043c019())
    {
        field_f8 = false;
        if (field_fa)
            fn_0043d1da(true);
        else if (vfunction33() && !g_00967af4->vfunction4())
        {
            field_d8 = field_d8 - 1;
            field_f4.m00--;
            fn_0043d1da(false);
        }
        field_f9 = false;
        field_fa = false;
    }
    else if (!field_f8 && (field_d8.m18 > 0 || field_104))
    {
        field_b0 += param_2;
        if (field_b0 >= 0.5f)
        {
            tMinMaxFloat* value = &field_b4;
            value->vfunction3(1.0f);
            field_f8 = true;
        }
        else
            fn_0043d046();
    }

    if (field_f4.m00 - g_0083bb28 != field_d8.m18)
        g_008e1060.fn_00423598(vfunction33()->field_1c);

    return param_1;
}
