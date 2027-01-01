// Unit:      unsorted/tState_Namespace_Credits__tState_Credits.cpp
// Functions: 0x00461946 to 0x00461bd0, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c

extern "C" __declspec( dllimport ) unsigned long __stdcall timeGetTime( void );
extern "C" __declspec( dllimport ) void __stdcall Sleep( unsigned long ms );

int fn_0046a5cd();
char fn_0046a713();
void *fn_0046a755();
void fn_0046aa58();
void fn_004d3306( long arg1 );

// The name of the screen.
extern char g_00844600[];

namespace tState_Namespace_Credits
{

// HYPOTHESIS: derives from tGameState, as the other states do, with a string at +0x1c; only
// the overrides written here and that of the pure virtual are declared. The destructor is
// implicit.
class tState_Credits : public tGameState
{
public:
    tState_Credits();
    virtual bool vfunction2();
    virtual void vfunction3();
    virtual bool vfunction4();
    virtual char *vfunction13();
    virtual void vfunction15(c_0046aa10_message *param_1);

    // HYPOTHESIS: shows the next part of the credits; false when it cannot.
    bool fn_00461ad4();

    int field_0c;
    double field_10;    // the tick (microseconds) of the last countdown step
    int field_18;    // HYPOTHESIS: the seconds left; at 0 the message 0x10000 is posted
    tString field_1c;
    int field_44;    // what 0x0046a5cd returned
};

// FUNCTION: STARFLEETOP 0x00461946
char *tState_Credits::vfunction13()
{
    return g_00844600;
}

// FUNCTION: STARFLEETOP 0x0046194c
bool tState_Credits::vfunction2()
{
    field_44 = fn_0046a5cd();
    field_0c = 0;
    field_1c = "";
    if (!fn_00461ad4())
    {
        fn_0046aa58();
        return true;
    }

    g_0084b47c->vfunction22(100.0, 0);
    unsigned long start = timeGetTime();
    while (g_0084b47c->vfunction6() && timeGetTime() - start < 5000)
        Sleep(1);
    g_0084b47c->vfunction21(6);
    return true;
}

// FUNCTION: STARFLEETOP 0x004619d5
bool tState_Credits::vfunction4()
{
    fn_004d3306((long)field_1c.mCharStr(0));
    g_0084b47c->vfunction22(100.0, 0);
    unsigned long start = timeGetTime();
    while (g_0084b47c->vfunction6() && timeGetTime() - start < 5000)
        Sleep(1);
    g_0084b47c->vfunction21(0x1c);
    return true;
}

// FUNCTION: STARFLEETOP 0x00461a40
void tState_Credits::vfunction3()
{
    c_0046aa10_message msg;

    double tick = static_cast<tFrameTimer *>(fn_0046a755())->mGetTick();
    if (tick - field_10 > 1000000.0)
    {
        field_10 = tick;
        if (field_18 > 0)
            field_18--;
        if (field_18 == 0)
        {
            msg.id = 0x10000;
            fn_0046aa2b(&msg);
        }
    }

    while (fn_0046aa10(&msg))
    {
        switch (msg.id)
        {
        case 2:
        case 0x10000:
            if (fn_00461ad4())
                continue;
            break;
        case 0x10001:
            break;
        default:
            continue;
        }
        fn_0046a713();
        return;
    }
}

// FUNCTION: STARFLEETOP 0x00461ad4
bool tState_Credits::fn_00461ad4()
{
    field_10 = static_cast<tFrameTimer *>(fn_0046a755())->mGetTick();
    field_18 = 10;
    if (field_1c.mStrLen() > 0)
        fn_004d3306((long)field_1c.mCharStr(0));
    field_0c++;
    field_1c = "CREDITS";
    field_1c.mAppendInt32s(field_0c, 1);
    return fn_004d31ed(field_1c.mCharStr(0), 1, 0, 640, 480);
}

// FUNCTION: STARFLEETOP 0x00461b4a
void tState_Credits::vfunction15(c_0046aa10_message *param_1)
{
    switch (param_1->m_04)
    {
    case 0x102:
    case 0x104:
        param_1->id = 0x10000;
        break;
    case 0x103:
        param_1->id = 0x10001;
        break;
    }
}

}

// FUNCTION: STARFLEETOP 0x00461b91
// FUNCTION: STARFLEETOP 0x00461b85
// FUNCTION: STARFLEETOP 0x00461b7b
tState_Namespace_Credits::tState_Credits g_0090d2b0;

// The constructor's definition below makes this unit emit the implicit destructor with the
// vftable.
// FUNCTION: STARFLEETOP 0x00461b9b ??1tState_Credits@tState_Namespace_Credits@@UAE@XZ

namespace tState_Namespace_Credits
{

// FUNCTION: STARFLEETOP 0x00461bd0
tState_Credits::tState_Credits()
{
}

}

// FUNCTION: STARFLEETOP 0x00461c07 ??_GtState_Credits@tState_Namespace_Credits@@UAEPAXI@Z
