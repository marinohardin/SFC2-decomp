// Unit:      unsorted/tNetMsg_kCreateSeeker.cpp
// Functions 0x004503ae to 0x004507b2. The symbol table lists them under tNetMsg_kCreateSeeker's
// destructor, but each only has a local of that type: they are methods of tShuttleBaySystem.
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tSensorGroupSystem.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079de88[];

// HYPOTHESIS: launches one of the field_f4 shuttles as a wild weasel (the "WeaselWarning" text):
// sends the create message for a seeker of kind 0x32 with the ID slot 37 gives.
// MATCH-ONLY: the casts to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x004503ae
bool tShuttleBaySystem::fn_004503ae()
{
    tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
    if (ship && field_f4 && fn_0045022a() && fn_00450346() && ship->vfunction32() != true)
    {
        tSensorGroupSystem* sensors = (tSensorGroupSystem*)((tShipSystems*)field_2c)->vfunction85();
        if (sensors && !sensors->field_18c)
        {
            tID id = ship->fID;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("NoLockOn", 0, (long)g_0079de88, 0.25f);
            return false;
        }

        // The original does not use the result.
        ship->vfunction12();
        tNetMsg_kCreateSeeker msg;
        msg.field_04 = vfunction38();
        msg.field_0d = 0xff;
        msg.field_0e = 0;
        msg.field_12 = 0;
        msg.field_0c = 0x32;
        msg.field_10 = 0x19;
        msg.field_08 = g_008e1060.mGetNextPlayerID();
        gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), 0.0);
        field_f4--;
        tMinMaxFloat* value = &field_3b8;
        value->vfunction3(0.0f);
        if (ship->vfunction59() >= 0)
        {
            ship->vfunction61();
            tID id = ship->fID;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("WeaselWarning", 4, (long)g_0079de88, 0.25f);
        }
        if (vfunction35())
            g_0084b47c->vfunction7(0x3e, -1);
        return true;
    }
    return false;
}

// HYPOTHESIS: fn_004503ae for the shuttles field_104 counts: the same create message with a zero
// field_10 and field_0e set, and no warning text.
// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x0045052a
bool tShuttleBaySystem::fn_0045052a()
{
    tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
    if (ship && field_104 && fn_0045022a() && fn_00450346() && ship->vfunction32() != true)
    {
        tSensorGroupSystem* sensors = (tSensorGroupSystem*)((tShipSystems*)field_2c)->vfunction85();
        if (sensors && !sensors->field_18c)
        {
            tID id = ship->fID;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("NoLockOn", 0, (long)g_0079de88, 0.25f);
            return false;
        }

        // The original does not use the result.
        ship->vfunction12();
        tNetMsg_kCreateSeeker msg;
        msg.field_04 = vfunction38();
        msg.field_0d = 0xff;
        msg.field_0c = 0x32;
        msg.field_0e = 1;
        msg.field_10 = 0;
        msg.field_12 = 0;
        msg.field_08 = g_008e1060.mGetNextPlayerID();
        gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), 0.0);
        field_104--;
        tMinMaxFloat* value = &field_3b8;
        value->vfunction3(0.0f);
        return true;
    }
    return false;
}

// HYPOTHESIS: fn_004503ae for the shuttles field_e8 counts: a seeker of kind 0x31 with a zero
// field_10.
// MATCH-ONLY: the casts to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x0045063f
bool tShuttleBaySystem::fn_0045063f()
{
    tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
    if (ship && field_e8 && fn_0045022a() && fn_00450346() && ship->vfunction32() != true)
    {
        tSensorGroupSystem* sensors = (tSensorGroupSystem*)((tShipSystems*)field_2c)->vfunction85();
        if (sensors && !sensors->field_18c)
        {
            tID id = ship->fID;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("NoLockOn", 0, (long)g_0079de88, 0.25f);
            return false;
        }

        tNetMsg_kCreateSeeker msg;
        msg.field_04 = vfunction38();
        msg.field_0d = 0xff;
        msg.field_0e = 0;
        msg.field_10 = 0;
        msg.field_12 = 0;
        msg.field_0c = 0x31;
        msg.field_08 = g_008e1060.mGetNextPlayerID();
        gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), 0.0);
        field_e8--;
        tMinMaxFloat* value = &field_3b8;
        value->vfunction3(0.0f);
        if (ship->vfunction59() >= 0)
        {
            ship->vfunction61();
            tID id = ship->fID;
            if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("WeaselWarning", 4, (long)g_0079de88, 0.25f);
        }
        if (vfunction35())
            g_0084b47c->vfunction7(0x3e, -1);
        return true;
    }
    return false;
}

// HYPOTHESIS: launches a seeker of kind 0x33 and takes one off field_c4's value. Above speed 40
// it warns, has the helm slow the ship down and sets field_4d4, so that the update tries again.
// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x004507b2
bool tShuttleBaySystem::fn_004507b2()
{
    tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
    if (field_2c && field_2c->vfunction44() == true)
    {
        field_4d4 = false;
        return false;
    }
    if (field_c4 > 0 && field_3b8 >= 1.0f && ship && fn_0045022a())
    {
        if (ship->vfunction63() <= 40.0f)
        {
            ship->vfunction62();
            tNetMsg_kCreateSeeker msg;
            msg.field_04 = -1;
            msg.field_0d = 0xff;
            msg.field_0c = 0x33;
            msg.field_0e = 0;
            msg.field_10 = 0;
            msg.field_12 = 0;
            msg.field_08 = g_008e1060.mGetNextPlayerID();
            gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), 0.0);
            field_c4 = field_c4 - 1;
            tMinMaxFloat* value = &field_3b8;
            value->vfunction3(0.0f);
            field_4d4 = false;
            return true;
        }

        tObject_0043c0f2* helm = (tObject_0043c0f2*)((tShipSystems*)ship->field_ad4)->vfunction80();
        tID id = ship->fID;
        if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
            g_0096908c->vfunction5("WeaselWarning", 0, (long)g_0079de88, 0.25f);
        if (helm && helm->field_0xf8)
            helm->fn_0043c56c(1);
        field_4d4 = true;
    }
    return false;
}
