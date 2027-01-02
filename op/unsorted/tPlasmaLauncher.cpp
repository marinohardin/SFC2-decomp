#include "unsorted/tPlasmaLauncher.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "Tiger/tsay.h"

int __cdecl fn_00453c60(const char* name, int a2, int a3);

extern tEntity *g_008e1090[];

// HYPOTHESIS: a per-kind byte table and a per-step int table, read by vfunction114.
extern signed char g_007a8cb4[];
extern int g_007a8cbc[];
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tObject_0042772f.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/fn_004e98af_owner.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tAICaptain.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;
// HYPOTHESIS: the IDs the launchers have fired at in the current step, and that step's time.
extern fn_005717f7_vector g_0092f100;
extern double g_0092f158;

class tObject;
// Written out in unsorted/fn_00425000.cpp (0x00425ed6).
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );

// HYPOTHESIS: the 16-byte record 0x004e98af appends to the ship's list at +0xae0.
struct fn_004e72fd_elem
{
    int field_0;
    double field_8;
};

// MATCH-ONLY: the search the launcher's step expands: whether the IDs hold this one.
inline bool fn_004e72fd_contains(std::vector<void*> &ids, tID id)
{
    // The end is read in the loop's test: a local for it swaps two registers in
    // 0x004e72fd.
    for (tID *entry = (tID *)ids.begin(); entry != (tID *)ids.end(); ++entry)
        if (*entry == id)
            return true;
    return false;
}

// HYPOTHESIS: the launcher's step. It counts its timers down by the elapsed time (param_1); a
// plasma I launcher (type 4) then fires at the first of the ship's contacts nearer than 100 that
// no other torpedo is after.
// FUNCTION: STARFLEETOP 0x004e72fd
void tPlasmaLauncher::vfunction39(float param_1)
{
    tEntityShip *ship = (tEntityShip *)vfunction33();
    tRepairableShipSystem::vfunction39(param_1);
    field_494 -= param_1;
    if (field_80 == 0 && fWeaponType != 4 && ship->field_874 != 1)
    {
        field_c0 += param_1;
        if (field_c0 >= 9.0f)
        {
            field_80 = 1;
            field_c0 = 9.0f;
        }
        field_9c.vfunction3(field_c0 * 0.11111111f);
    }
    if (field_488 > 0.0f)
    {
        field_488 -= param_1;
        if (field_488 <= 0.0f)
        {
            fn_004e7be1();
            field_488 = 0.0f;
        }
    }
    if (field_498 > 0.0f)
    {
        field_498 -= param_1;
        if (field_498 <= 0.0f)
            field_498 = 0.0f;
    }

    double now = g_00c7c148;
    if (now - field_4a0 < 100000.0)
        return;
    fn_0090be9c_type *source = g_0090be9c;
    field_4a0 = (double)source->vfunction7() / (double)source->field_20 * 20000.0 + now;
    if (fWeaponType != 4 || field_494 >= 0.0f)
        return;

    field_494 = -1.0f;
    unsigned short charges = fn_004e770a();
    tEntityShip *owner = (tEntityShip *)vfunction33();
    if (!owner || !charges || !field_fc)
        return;
    if (field_fc == 8)
        charges--;
    if (charges <= 0 || vfunction134() != true || owner->vfunction59() != -1 || owner->vfunction32() == true)
        return;

    int *contacts = owner->field_0x180;
    if (!contacts)
        return;
    int count = owner->field_0x184;
    if (!count)
        return;
    if (g_0090bef0 != g_0092f158)
    {
        // MATCH-ONLY: the clock's member (+0x18) read through the object, so that VC6 loads it again.
        g_0092f158 = *(double *)((char *)&g_0090bed8 + 0x18);
        // MATCH-ONLY: the range erase (0x00425ed6), kept as a vector of tObject pointers'.
        std::vector< tObject* > &fired = *(std::vector< tObject* > *)&g_0092f100;
        fired.erase( fired.begin(), fired.end() );
    }
    int team = owner->fTeam;
    for (int i = 0; i < count; i++)
    {
        tEntity *entity = g_008e1060.mFindID(contacts[i]);
        if (entity && g_008e1060.mGetDistanceFromEntities(owner, entity) < 100.0f)
        {
            tEntityShip *other = (tEntityShip *)g_008e1060.fn_0042496f(contacts[i]);
            if (vfunction132((int)entity) && other
                && (other->fn_00419c87() || other->field_874 == 1)
                && !gObject_0090be60->fn_00427623(contacts[i], team))
            {
                bool taken = false;
                // MATCH-ONLY: the cast to tHexPoint; 0x005e8f21 is claimed as its accessor. Here it
                // returns the last entity of the list.
                for (tEntity *e = g_008e1060.fn_0055f269();
                    e && e != (tEntity *)((tHexPoint *)&g_008e1060)->fn_005e8f21(); e = e->fPrev)
                {
                    tEntity_Weapon *weapon = g_008e1060.mCastToWeapon(e);
                    // HYPOTHESIS: the int at +0x1bc is a weapon entity's type, as in 0x004e2cfb.
                    if (weapon && *(int *)weapon->field_0x1bc == 4)
                    {
                        tID id = entity->fID;
                        if (weapon->vfunction12() == id)
                        {
                            taken = true;
                            break;
                        }
                    }
                }
                if (!taken)
                {
                    if (fn_004e72fd_contains(*(std::vector<void*> *)&g_0092f100, entity->fID))
                        taken = true;
                }
                if (!entity->fIsAlive)
                    taken = true;
                if (!taken)
                {
                    fn_004e72fd_elem record;
                    record.field_0 = contacts[i];
                    record.field_8 = now;
                    ((fn_004e98af_owner *)&owner->field_ae0)->fn_004e98af((int)&record);
                    vfunction149(0, contacts[i]);
                    ((tObject_0042772f *)&g_0092f100)->fn_0042772f(contacts[i]);
                    field_494 = field_48c;
                    return;
                }
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x004e770a
int tPlasmaLauncher::fn_004e770a()
{
    int count = 0;
    if (field_3c >= field_38)
        count = 1;
    if (fSecondCharge >= field_38)
        count++;
    if (fThirdCharge >= field_38)
        count++;
    if (fFourthCharge >= field_38)
        count++;
    char banks = vfunction106();
    if (count <= banks)
        return count;
    return banks;
}

// FUNCTION: STARFLEETOP 0x004e775b
unsigned tPlasmaLauncher::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
    if ((aFlags & 8) > 0 || ((aFlags & 0x20) <= 0 && (aFlags & 0x80) > 0))
        aFlags = vfunction24((int)&s, aFlags, mode);
    return aFlags;
}

// FUNCTION: STARFLEETOP 0x004e779b
float tPlasmaLauncher::vfunction142(char param_1, unsigned char param_2)
{
    if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
        return 0.0f;
    float result = 0.0f;
    if (param_2 == 0)
    {
        switch (fProjectileType)
        {
        case 0:
            result = 3.0f;
            break;
        case 1:
            result = 2.0f;
            break;
        case 2:
        case 7:
            goto L_one;
        case 3:
            if (fWeaponType == 3)
                goto L_zero;
            goto L_one;
        case 4:
        case 5:
        L_zero:
            result = 0.0f;
            break;
        case 6:
            goto L_five;
        }
    }
    else
    {
        switch (fProjectileType)
        {
        case 0:
        L_five:
            return 5.0f;
        case 1:
            return 4.0f;
        case 2:
            return 2.5f;
        case 6:
            goto L_five;
        case 7:
        L_one:
            result = 1.0f;
            break;
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x004e7869
float tPlasmaLauncher::vfunction143(char param_1, unsigned char param_2)
{
    if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
        return 0.0f;
    float result = 0.0f;
    switch (fProjectileType)
    {
    case 0:
        if (field_fc != 0)
            return 4.66f;
        goto L_three;
    case 1:
        if (field_fc == 0)
            result = 2.66f;
        else
            result = 4.0f;
        break;
    case 2:
        if (field_fc == 0)
            result = 2.33f;
        else
            result = 3.33f;
        break;
    case 3:
        if (fWeaponType != 3)
            goto L_twofive;
        goto L_one67;
    case 4:
    L_one67:
        result = 1.67f;
        break;
    case 5:
        result = 0.0f;
        break;
    case 6:
    L_three:
        result = 3.0f;
        break;
    case 7:
    L_twofive:
        result = 2.5f;
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x004e7949
tPlasmaLauncher::tPlasmaLauncher(int param_1, fn_004e1e99_arg* param_2)
    : tBaseWeapon(param_1)
{
    static fn_0040ce21_type marker("Medic!");
    field_470 = false;
    fWeaponType = param_2->field_00;
    field_100 = param_2->field_04;
    field_104 = param_2->field_08;
    field_108 = param_2->field_0c;
    field_3c = 0.0f;
    fSecondCharge = 0.0f;
    fThirdCharge = 0.0f;
    fFourthCharge = 0.0f;
    field_488 = 0.0f;
    field_498 = 0.0f;
    field_494 = field_48c = 0.109375f;
    switch (fWeaponType)
    {
    case 0:
        field_18 = fn_00453c60("PlasmaRLauncher", 220170, 0);
        vfunction125(0);
        break;
    case 1:
        field_18 = fn_00453c60("PlasmaSLauncher", 126070, 0);
        vfunction125(1);
        break;
    case 2:
        field_18 = fn_00453c60("PlasmaGLauncher", 78380, 0);
        vfunction125(2);
        break;
    case 3:
        field_18 = fn_00453c60("PlasmaFLauncher", 46750, 0);
        vfunction125(3);
        break;
    case 4:
        field_18 = fn_00453c60("PlasmaILauncher", 46750, 0);
        vfunction125(4);
        break;
    case 5:
        field_18 = fn_00453c60("PlasmaDLauncher", 46750, 0);
        vfunction125(5);
        break;
    case 6:
        field_18 = fn_00453c60("PlasmaXLauncher", 220170, 0);
        vfunction125(6);
        break;
    case 7:
        field_18 = fn_00453c60("PlasmaELauncher", 220170, 0);
        vfunction125(7);
        break;
    }
    field_fc = 0;
    vfunction65(0);
    vfunction124(0);
    // HYPOTHESIS: a tValue<long> at +0x80, a tMinMaxFloat at +0x9c and a float at +0xc0, the
    // layout tBatterySystem has; tBaseWeapon declares these offsets as padding.
    tValue<long>* mode = &field_80;
    tMinMaxFloat* level = &field_9c;
    level->vfunction5(0.0f);
    level->vfunction4(1.0f);
    if (fWeaponType == 4)
    {
        *mode = 0;
        level->vfunction3(0.0f);
    }
    else
    {
        *mode = 1;
        level->vfunction3(1.0f);
    }
    field_c0 = 0.0f;
    field_4a0 = 0.0;
    vfunction148();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e7bb7 _$E27

// FUNCTION: STARFLEETOP 0x004e7bb8
void tPlasmaLauncher::vfunction80()
{
    if (field_10 == 0)
    {
        if (field_488 == 0.0f)
            field_488 = 0.25f;
    }
    else
        tBaseWeapon::vfunction80();
}

// HYPOTHESIS: a member that only passes on to the base class; 0x004e72fd calls it when the timer
// at field_488 runs out.
// FUNCTION: STARFLEETOP 0x004e7be1
void tPlasmaLauncher::fn_004e7be1()
{
    tBaseWeapon::vfunction80();
}

// FUNCTION: STARFLEETOP 0x004e7be6
void tPlasmaLauncher::vfunction105(int param_1)
{
    tBaseWeapon::vfunction105(param_1);
}

extern char g_0090b750;

// Charges the banks as tBaseWeapon's slot 74 does, with each bank's share scaled by slot 146.
// HYPOTHESIS: a plasma I launcher (type 4) without field_fc charges its first bank only.
// FUNCTION: STARFLEETOP 0x004e7bf7
float tPlasmaLauncher::vfunction74(float param_1, float param_2)
{
    if (field_45)
    {
        float avail = param_1 * param_2;
        if (vfunction106() > 0)
        {
            // HYPOTHESIS: 0x00518603 is tAIECMOfficer's slot, called directly with ecx = 0x0090bed8,
            // the global taken as the officer's tExtraEnergyRequest part.
            field_d8 = ((tAIECMOfficer *)((char *)&g_0090bed8 - 0x14))->tAIECMOfficer::vfunction3_for_tExtraEnergyRequest() * fMainWeaponPowerRequest * param_2;
            float thresh = g_0090b750 ? field_d8 : 0.0f;
            int banks = vfunction106();
            float m;
            if (avail > field_d8)
                m = field_d8;
            else
                m = avail;
            if (vfunction144() > 0)
                m = (float)vfunction146() * m;
            if (vfunction144() == 0)
            {
                m = 0.0f;
                field_3c = 0.0f;
            }
            if (fHolding < 1 && avail >= thresh)
            {
                float *p = &field_3c;
                *p = m + *p;
                avail = avail - m;
                param_1 = param_1 - fMainWeaponPowerRequest;
                fn_004d82e3(&param_1);
                fn_004d82cd(p);
            }
            else if (fHolding < 1)
            {
                m = param_2;
                field_3c -= m;
                if (field_3c < 0.0f)
                    field_3c = 0.0f;
            }
            if (fWeaponType == 4 && !field_fc)
            {
                m = param_2;
                fSecondCharge -= m;
                if (fSecondCharge < 0.0f)
                    fSecondCharge = 0.0f;
                m = param_2;
                fThirdCharge -= m;
                if (fThirdCharge < 0.0f)
                    fThirdCharge = 0.0f;
                m = param_2;
                fFourthCharge -= m;
                if (fFourthCharge < 0.0f)
                    fFourthCharge = 0.0f;
            }
            else
            {
                if (banks > 1 && avail >= thresh && fHolding < 2)
                {
                    if (avail > field_d8)
                        m = field_d8;
                    else
                        m = avail;
                    if (vfunction144() > 0)
                        m = (float)vfunction146() * m;
                    if (vfunction144() == 0)
                        m = 0.0f;
                    float *p = &fSecondCharge;
                    *p = m + *p;
                    avail = avail - m;
                    param_1 = param_1 - fMainWeaponPowerRequest;
                    fn_004d82e3(&param_1);
                    fn_004d82cd(p);
                }
                else if (fHolding < 2)
                {
                    m = param_2;
                    fSecondCharge -= m;
                    if (fSecondCharge < 0.0f)
                        fSecondCharge = 0.0f;
                }
                if (banks > 2 && avail >= thresh && fHolding < 3)
                {
                    if (avail > field_d8)
                        m = field_d8;
                    else
                        m = avail;
                    if (vfunction144() > 0)
                        m = (float)vfunction146() * m;
                    if (vfunction144() == 0)
                        m = 0.0f;
                    float *p = &fThirdCharge;
                    *p = m + *p;
                    avail = avail - m;
                    param_1 = param_1 - fMainWeaponPowerRequest;
                    fn_004d82e3(&param_1);
                    fn_004d82cd(p);
                }
                else if (fHolding < 3)
                {
                    m = param_2;
                    fThirdCharge -= m;
                    if (fThirdCharge < 0.0f)
                        fThirdCharge = 0.0f;
                }
                if (banks > 3 && avail >= thresh && fHolding < 4)
                {
                    if (avail > field_d8)
                        m = field_d8;
                    else
                        m = avail;
                    if (vfunction144() > 0)
                        m = (float)vfunction146() * m;
                    if (vfunction144() == 0)
                        m = 0.0f;
                    float *p = &fFourthCharge;
                    *p = m + *p;
                    avail = avail - m;
                    param_1 = param_1 - fMainWeaponPowerRequest;
                    fn_004d82e3(&param_1);
                    fn_004d82cd(p);
                }
                else if (fHolding < 4)
                {
                    m = param_2;
                    fFourthCharge -= m;
                    if (fFourthCharge < 0.0f)
                        fFourthCharge = 0.0f;
                }
            }
            vfunction147();
            if (fFourthCharge == field_38)
            {
                if ((char)fHolding != 4)
                    vfunction124(4);
            }
            else if (fThirdCharge == field_38)
            {
                if ((char)fHolding != 3)
                    vfunction124(3);
            }
            else if (fSecondCharge == field_38)
            {
                if ((char)fHolding != 2)
                    vfunction124(2);
            }
            else if (field_3c == field_38)
            {
                if ((char)fHolding != 1)
                {
                    field_46 = 1;
                    vfunction124(1);
                }
            }
            else
            {
                if ((char)fHolding != 0)
                {
                    vfunction124(0);
                    // MATCH-ONLY: the return places the call the five branches share here, as in
                    // tBaseWeapon's slot 74.
                    return param_1;
                }
            }
        }
        else
        {
            field_d8 = 0.0f;
        }
    }
    return param_1;
}

// FUNCTION: STARFLEETOP 0x004e80b0
void tPlasmaLauncher::vfunction125(int aValue)
{
    unsigned param_1 = aValue;
    float local_8 = 0.0f;
    switch (fWeaponType)
    {
    case 0:
    case 6:
    case 7:
        fProjectileType = param_1;
        break;
    case 1:
        if (param_1 < 1)
            aDebugPart->mSendLine("Plasma Larger than an S attempted to be loaded into an S", tDebugPart::kDebugger);
        else
            fProjectileType = param_1;
        break;
    case 2:
        if (param_1 < 2)
            aDebugPart->mSendLine("Plasma Larger than an G attempted to be loaded into an G", tDebugPart::kDebugger);
        else
            fProjectileType = param_1;
        break;
    case 3:
        if (param_1 < 3)
            aDebugPart->mSendLine("Plasma Larger than an F attempted to be loaded into an F", tDebugPart::kDebugger);
        else
            fProjectileType = param_1;
        break;
    case 4:
        if (param_1 < 4)
            aDebugPart->mSendLine("Plasma Larger than an I attempted to be loaded into an I", tDebugPart::kDebugger);
        else
            fProjectileType = param_1;
        break;
    case 5:
        if (param_1 < 5)
            aDebugPart->mSendLine("Plasma Larger than an I attempted to be loaded into an I", tDebugPart::kDebugger);
        else
            fProjectileType = param_1;
        break;
    }
    if (field_fc && field_4a8 == 0 && param_1 == 3)
        local_8 = 0.35714287f;
    else if (field_fc && field_4a8 == 1 && param_1 == 3)
        local_8 = 0.41666666f;
    else if (field_fc && field_4a8 == 2 && param_1 == 3)
        local_8 = 0.5f;
    else
    {
        // MATCH-ONLY: mixing the local and the member in the tests keeps the original's repeated compares.
        int iVar4 = field_4a8;
        if (iVar4 == 0 && param_1 == 1)
            local_8 = 0.8888889f;
        else if (field_4a8 == 0 && param_1 == 2)
            local_8 = 0.7777778f;
        else if (field_4a8 == 0 && param_1 == 3)
            local_8 = 0.5555556f;
        else if (iVar4 == 1 && param_1 == 2)
            local_8 = 0.875f;
        else if (field_4a8 == 1 && param_1 == 3)
            local_8 = 0.625f;
        else if (iVar4 == 2 && param_1 == 3)
            local_8 = 0.71428573f;
    }
    vfunction65(field_fc);
    field_4a8 = param_1;
    vfunction126(local_8);
}

// FUNCTION: STARFLEETOP 0x004e82bf
bool tPlasmaLauncher::vfunction134()
{
    return field_38 <= field_3c && vfunction106() > 0 && vfunction64();
}

// FUNCTION: STARFLEETOP 0x004e82f0
void tPlasmaLauncher::vfunction124(int param_1)
{
    fHolding = param_1;
    field_34 = (4 - param_1) * fMainWeaponPowerRequest;
    switch (fProjectileType)
    {
    case 0:
        if (!field_fc)
        {
            vfunction71(param_1 * 3.0f);
            break;
        }
        // falls through
    case 6:
        vfunction71(param_1 * 5.0f);
        break;
    case 1:
        if (!field_fc)
            vfunction71(param_1 * 2.0f);
        else
            vfunction71(param_1 * 4.0f);
        break;
    case 2:
        if (!field_fc)
            vfunction71(param_1);
        else
            vfunction71(param_1 * 2.5f);
        break;
    case 3:
        if (fWeaponType == 3)
            vfunction71(0.0f);
        else
            vfunction71(param_1);
        break;
    case 4:
        if (fWeaponType == 4)
            vfunction71(0.0f);
        else
            vfunction71(param_1);
        break;
    case 7:
        vfunction71(param_1);
        break;
    }
}

// FUNCTION: STARFLEETOP 0x004e83ab
float tPlasmaLauncher::vfunction114(unsigned char param_1, int param_2, int param_3)
{
    if (param_3 >= 11)
        param_3 = 10;
    return g_007a8cb4[fProjectileType] * g_007a8cbc[param_3];
}

// FUNCTION: STARFLEETOP 0x004e83d8
float tPlasmaLauncher::vfunction118(unsigned char param_1)
{
    return g_007a8cb4[fProjectileType];
}

// FUNCTION: STARFLEETOP 0x004e83f3
void tPlasmaLauncher::vfunction148()
{
    float local_8;

    field_148.fn_0050bfaa();
    field_148.fn_004d6fd4();
    local_8 = 300.0f;
    field_148.fn_004d6f22(&local_8, 1);
}

// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_007a8cb0[];
extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;

// HYPOTHESIS: launches a torpedo from the count field_80 holds; returns 0 once it is away,
// otherwise a status value.
// FUNCTION: STARFLEETOP 0x004e8423
int tPlasmaLauncher::vfunction137()
{
    fn_owner_slot79_result *helm = field_2c->vfunction80();
    if (helm && helm->fn_0043c019())
    {
        g_0096908c->vfunction5("ErraticSeeking", 0, (long)g_007a8cb0, 0.25f);
        return 4;
    }

    int cloak = ((tShipSystems *)((tEntityShip *)field_2c->vfunction108())->field_ad4)->vfunction96();
    tEntityShip *ship = (tEntityShip *)vfunction33();
    if (cloak && ship->vfunction32())
        return 4;

    if (!vfunction64() && field_488 < 1e-08)
        return 0x20;

    tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)field_2c)->vfunction85();
    if (sensors && !sensors->field_18c)
    {
        tID id = ((tEntity *)field_2c->vfunction108())->fID;
        if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
            g_0096908c->vfunction5("NoLockOn", 0, (long)g_007a8cb0, 0.25f);
        return 0x40;
    }

    if (ship && ship->vfunction32() == true)
        return 8;

    if (fTarget == -1)
        return 0x40;

    if (!vfunction132(0))
        return 4;

    if (field_80.m18 > 0)
    {
        field_80 = field_80.m18 - 1;
        tMinMaxFloat *value = &field_9c;
        field_c0 = 0.0f;
        value->vfunction3(0.0f);

        tID id = ((tEntity *)field_2c->vfunction108())->fID;
        if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id
            && ((tEntityShip *)field_2c->vfunction108())->vfunction59() >= 0)
            g_0096908c->vfunction5("WeaselWarning", 3, (long)g_007a8cb0, 0.25f);

        ((tEntityShip *)field_2c->vfunction108())->vfunction61();
        fn_004e917f(fn_004d786e());
        return 0;
    }
    return 8;
}

// HYPOTHESIS: launches at the current target, up to five times with param_1; returns 0 once a
// torpedo is away, otherwise a status value.
// FUNCTION: STARFLEETOP 0x004e861e
int tPlasmaLauncher::vfunction136(char param_1)
{
    tEntityShip *ship = (tEntityShip *)vfunction33();
    if (ship == 0)
        return 0x20;
    bool fired = false;
    int count = 0;
    int result;
    while ((result = fn_004d87e3(0)) == 0x200 || result == 0x20
        || (result != 0x100 && result != 0x80 && result != 0x40))
    {
        fn_owner_slot79_result *helm = field_2c->vfunction80();
        if (helm && helm->fn_0043c019())
        {
            result = 4;
            g_0096908c->vfunction5("ErraticSeeking", 0, (long)g_007a8cb0, 0.25f);
            break;
        }
        if (field_38 > field_3c || field_498 > 0.0001f || (fWeaponType == 4 && field_fc == 10))
        {
            result = 8;
            break;
        }
        tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)field_2c)->vfunction85();
        if (sensors && !sensors->field_18c)
        {
            tID id = ((tEntity *)field_2c->vfunction108())->fID;
            if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
                g_0096908c->vfunction5("NoLockOn", 0, (long)g_007a8cb0, 0.25f);
            return 0x40;
        }
        if (fTarget == -1 || vfunction140() == 5)
        {
            result = 0x40;
            break;
        }
        if (ship->field_874 == 1 && ship->field_b0c > 0.0f)
        {
            result = 8;
            break;
        }
        if (!vfunction132(0))
        {
            result = 4;
            break;
        }
        if (!vfunction64() && field_488 < 1e-08)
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
        if (fWeaponType != 4)
            vfunction103();
        else
            field_3c -= field_38;
        field_46 = 1;
        if (fWeaponType == 4)
            field_498 = 1.0f;
        float angle = fn_004d786e();
        if (field_fc == 10)
            fn_004e8e88(angle);
        else
            fn_004e8c69(angle, fTarget);
        fired = true;
        ship->fn_004168f4();
        vfunction65(field_fc);
        vfunction147();
        count++;
        if (fWeaponType == 4 || !param_1 || count >= 5)
            break;
    }
    if (fired)
        return 0;
    else
        return result;
}

// HYPOTHESIS: launches at the entity param_2 names, up to five times with param_1; returns 0 once
// a torpedo is away, otherwise a status value.
// FUNCTION: STARFLEETOP 0x004e88c6
int tPlasmaLauncher::vfunction149(char param_1, int param_2)
{
    tEntityShip *ship = (tEntityShip *)vfunction33();
    if (ship == 0)
        return 0x20;
    bool fired = false;
    int count = 0;
    int result;
    for (;;)
    {
        int target = fTarget;
        fTarget = param_2;
        result = fn_004d87e3(0);
        fTarget = target;
        if (result != 0x200 && result != 0x20)
            break;
        // HYPOTHESIS: field_2c is the ship's systems, as in tMaulerBeam's 0x004e1c06.
        fn_owner_slot79_result *other = ((fn_owner_type *)field_2c)->vfunction80();
        if (other != 0 && other->fn_0043c019())
        {
            result = 4;
            break;
        }
        if (field_38 > field_3c)
        {
            result = 8;
            break;
        }
        tEntity *entity;
        if (param_2 >= 0 && param_2 < 0x4000)
            entity = g_008e1090[param_2];
        else
            entity = 0;
        if (!vfunction132((int)entity))
        {
            result = 4;
            break;
        }
        if (ship->field_874 == 1 && ship->field_b0c > 0.0f)
        {
            result = 8;
            break;
        }
        if (!vfunction64() && !(field_488 > 1e-08))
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
        if (fWeaponType != 4)
            vfunction103();
        else
            field_3c -= field_38;
        field_46 = 1;
        float angle = fn_004d786e();
        fn_004e8c69(angle, param_2);
        ship->fn_004168f4();
        fired = true;
        vfunction65(field_fc);
        vfunction147();
        count++;
        if (fWeaponType == 4 || !param_1 || count >= 5)
            break;
    }
    if (fired)
        return 0;
    return result;
}

// FUNCTION: STARFLEETOP 0x004e8a69
void tPlasmaLauncher::vfunction65(char param_1)
{
    char cVar1 = field_fc;
    float local_c = 0.0f;
    if (param_1 == 1)
        param_1 = 8;
    int iVar2 = fWeaponType;
    if (iVar2 == 6 || iVar2 == 7)
        field_fc = 0;
    else
        field_fc = param_1;
    int uVar3 = fProjectileType;
    fMainWeaponPowerRequest = 0.0f;
    if (param_1 == 0 || param_1 == 10)
        vfunction141(0);
    else
        vfunction141(3);
    switch (uVar3)
    {
    case 0:
        if (param_1 == 0)
        {
            if (cVar1 != 0)
                local_c = 0.64285713f;
            goto L_case6;
        }
        if (cVar1 == 0)
            local_c = 1.5555556f;
        field_38 = 14.0f;
        field_34 = 4.66f;
        break;
    case 6:
    L_case6:
        field_38 = 9.0f;
        field_34 = 3.0f;
        break;
    case 1:
        if (param_1 == 0)
        {
            if (cVar1 != 0)
                local_c = 0.6666667f;
            field_38 = 8.0f;
            field_34 = 2.66f;
        }
        else
        {
            if (cVar1 == 0)
                local_c = 1.5f;
            field_38 = 12.0f;
            field_34 = 4.0f;
        }
        break;
    case 2:
        if (param_1 == 0)
        {
            if (cVar1 != 0)
                local_c = 0.7f;
            field_38 = 7.0f;
            field_34 = 2.33f;
        }
        else
        {
            if (cVar1 == 0)
                local_c = 1.4285715f;
            field_38 = 10.0f;
            field_34 = 3.33f;
        }
        break;
    case 3:
        vfunction141(0);
        field_fc = 0;
        field_38 = 5.0f;
        if (fWeaponType != 3)
        {
            field_34 = 2.5f;
            break;
        }
        goto L_004e8c01;
    case 4:
    case 5:
        vfunction141(0);
        if (param_1 != 8 && param_1 != 10)
            field_fc = 0;
        if (fWeaponType == 4)
        {
            field_38 = 5.0f;
    L_004e8c01:
            field_34 = 1.67f;
        }
        else
        {
            field_38 = 5.0f;
            field_34 = 1.67f;
        }
        break;
    case 7:
        field_34 = 2.5f;
        field_38 = 7.5f;
    }
    vfunction126(local_c);
    fMainWeaponPowerRequest = field_34;
    vfunction124(fHolding);
}
