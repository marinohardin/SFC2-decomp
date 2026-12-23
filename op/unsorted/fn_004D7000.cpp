// HYPOTHESIS: the object is a counted array of 16-byte records at +4; the two callees
// are cdecl range helpers (sort, then compact) whose real names are unknown.
struct fn_004d703f_Array
{
    unsigned char m_count;
    unsigned char m_pad[3];
    char m_items[1][16];

    void fn_004d703f();
    float fn_004d707c(unsigned char index);
    unsigned char fn_004d7099(float value);
    float fn_004d70ce(unsigned char index);
};

void fn_004d8999(void* first, void* last, int arg);
void* fn_004d8967(void* first, void* last);

// FUNCTION: STARFLEETOP 0x004d703f
void fn_004d703f_Array::fn_004d703f()
{
    fn_004d8999(m_items, m_items[m_count], 0);
    m_count = ((char*)fn_004d8967(m_items, m_items[m_count]) - (char*)m_items) >> 4;
}

// FUNCTION: STARFLEETOP 0x004d707c
float fn_004d703f_Array::fn_004d707c(unsigned char index)
{
    if (index < m_count)
        return *(float*)m_items[index];
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004d7099
unsigned char fn_004d703f_Array::fn_004d7099(float value)
{
    unsigned char i = 0;
    if (m_count <= 0)
        return 0xff;
    while (value > *(float*)m_items[i]) {
        i++;
        if (i >= m_count)
            return 0xff;
    }
    return i;
}

// FUNCTION: STARFLEETOP 0x004d70ce
float fn_004d703f_Array::fn_004d70ce(unsigned char index)
{
    if (index < m_count)
        return *(float*)(m_items[index] + 4);
    return 0.0f;
}

#include "unsorted/tValueBase.h"

// MATCH-ONLY: the constructor below has the constructors of tValueBase and tNotifier expanded
// inline, which unsorted/tValueBase.h declares out of line, and calls the set's (0x004d1b74);
// the pragma keeps that call.
#pragma inline_depth( 0 )
inline tNotifier::tNotifier()
{
}
#pragma inline_depth()

inline tValueBase::tValueBase()
{
}

#include "unsorted/tBaseWeapon.h"
#include "unsorted/tIndividualShipSystem.h"

#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tApplication.h"
#include "Tiger/tvectormath.h"

// MATCH-ONLY: the constructor below has slot 58 (0x00436704) expanded inline; its body is in
// unsorted/fn_0043665C.cpp.
inline void tIndividualShipSystem::vfunction59(int param_1)
{
    vfunction57(param_1);
    vfunction55(param_1);
}

// HYPOTHESIS: whether the setting has been read, and the "Debug" setting "WriteDamageFile".
extern bool g_0092eabc;
extern bool g_0092eabd;

// FUNCTION: STARFLEETOP 0x004d70eb
tBaseWeapon::tBaseWeapon(int param_1)
{
    fn_004e2b02_ship_type* ship = (fn_004e2b02_ship_type*)param_1;
    field_c4 = -1;
    fTarget = -1;
    field_d0 = -1;
    vfunction59(0x80);
    fNumofArcs = 0;
    pad_136[0] = 1;
    field_38 = 1.0f;
    field_2c = (fn_owner_type*)ship->field_ad4;
    *(int*)&pad_136[0x144 - 0x136] = ship->field_1c;
    fWeaponType = -1;
    field_fc = 0;
    field_100 = 0;
    field_104 = 0;
    field_108 = 0;
    fProjectileType = 0;
    field_110 = 0;
    fCenterLine = 0;
    ((tPoint3*)&pad_136[0x137 - 0x136])->mSet(0.0f, 0.0f, 0.0f);
    fMainWeaponPowerRequest = 0.0f;
    *(int*)pad_f0 = -1;
    field_114 = -1;
    field_f4 = -1.0f;
    field_d8 = 0.0f;
    if (!g_0092eabc)
    {
        g_0092eabc = true;
        g_0092eabd = g_p008cc580->vfunction5("Debug", "WriteDamageFile", 0) != 0;
    }
    field_cc = 12;
    fSecondCharge = 0.0f;
    fThirdCharge = 0.0f;
    fFourthCharge = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004d7270
void tBaseWeapon::vfunction51()
{
    tRepairableShipSystem::vfunction51();
    if (field_10 <= 0)
    {
        vfunction100();
    }
    else
    {
        vfunction102();
    }
}

// FUNCTION: STARFLEETOP 0x004d7292
void tBaseWeapon::vfunction52()
{
    tIndividualShipSystem::vfunction52();
    if (vfunction106())
    {
        vfunction62();
    }
}

// FUNCTION: STARFLEETOP 0x004d72b4
void tBaseWeapon::vfunction53(int param_1)
{
    tRepairableShipSystem::vfunction53(param_1);
    if (field_10 <= 0)
    {
        vfunction100();
    }
    else
    {
        vfunction102();
    }
}

// FUNCTION: STARFLEETOP 0x004d72dc
void tBaseWeapon::vfunction54(int param_1)
{
    tRepairableShipSystem::vfunction54(param_1);
    if (vfunction106())
    {
        vfunction62();
    }
}

// FUNCTION: STARFLEETOP 0x004d7304
int tBaseWeapon::vfunction108()
{
    return field_104 + 1;
}

// FUNCTION: STARFLEETOP 0x004d730c
float tBaseWeapon::vfunction109()
{
    return fSecondCharge;
}

// FUNCTION: STARFLEETOP 0x004d7313
float tBaseWeapon::vfunction110()
{
    return fThirdCharge;
}

// FUNCTION: STARFLEETOP 0x004d731a
float tBaseWeapon::vfunction111()
{
    return fFourthCharge;
}

// FUNCTION: STARFLEETOP 0x004d7321
void tBaseWeapon::vfunction124(int param_1)
{
    fHolding = param_1;
}

// FUNCTION: STARFLEETOP 0x004d732e
void tBaseWeapon::vfunction125(int param_1)
{
    fProjectileType = param_1;
}

// FUNCTION: STARFLEETOP 0x004d733b
int tBaseWeapon::vfunction129()
{
    return field_114;
}

// FUNCTION: STARFLEETOP 0x004d7342
bool tBaseWeapon::vfunction138()
{
    return vfunction106() > 0;
}

// FUNCTION: STARFLEETOP 0x004d7354
void* tBaseWeapon::vfunction139()
{
    // HYPOTHESIS: returns the address of an embedded member at offset 0x80.
    return &field_80;
}

// FUNCTION: STARFLEETOP 0x004d735b
char tBaseWeapon::vfunction66()
{
    return field_fc;
}

// FUNCTION: STARFLEETOP 0x004d7362
char tBaseWeapon::vfunction140()
{
    if (fn_004d76f8() == true) {
        return 5;
    }
    return field_110;
}

// FUNCTION: STARFLEETOP 0x004d7378
void tBaseWeapon::vfunction141(char param_1)
{
    field_110 = param_1;
}

// FUNCTION: STARFLEETOP 0x004d7385
// FUNCTION: STARFLEETOP 0x004d73a1
tBaseWeapon::~tBaseWeapon()
{
}
