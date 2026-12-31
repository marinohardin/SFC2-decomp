// Unit:      unsorted/tState_Namespace_Startup__tState_Startup.cpp
// Functions: 0x004840fc to 0x004848a2, 17 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/fn_005d9b26_object.h"
#include "unsorted/tGameState.h"
#include "unsorted/tValueI.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tMyApp.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tState_Namespace_LoadSave__tState_Load.h"

// "StarfleetCommand2", defined in unsorted/fn_00484000.cpp.
extern std::string g_009155f8;

// HYPOTHESIS: the two names the function at 0x0048415d hands on (the control's and the error
// dialog's).
extern char *g_0084b4b8;
extern char *g_0084b4bc;
// HYPOTHESIS: the control names and the value name the function at 0x00484102 registers.
extern char *g_0084b490[2][2];
extern char *g_0084b4c0;

// Two control ID/name pairs followed by 0x7fffffff and a null pointer.
extern char g_0084b4a0[];
extern char g_0096ecf8[];
void *fn_0046a755();
char __fastcall fn_00529741(char *data);
void fn_004d33d4(long id, tString text);
void fn_0046aa58();
void fn_004d3306(long arg1);
void fn_0050ebc4();
void fn_0060d7c6();

// HYPOTHESIS: the application object at 0x00898c28 (unsorted/fn_0040C26C.cpp); 0x0040c28c returns
// its address until the application shuts down.
class fn_0040c28c_object;
extern fn_0040c28c_object g_00898c28;
fn_0040c28c_object *fn_0040c28c();

// "SelectGame", the state that follows this one.
extern char *g_0084b484;
// HYPOTHESIS: set while 0x004845b3 calls the application's slot 24, so that it does not re-enter.
extern bool g_0091565c;
// HYPOTHESIS: counts the calls of 0x004845b3, up to one.
extern int g_00915660;

// HYPOTHESIS: tState_Namespace_Startup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Startup { class tState_Startup : public tGameState
{
public:
	tState_Startup();
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();	// slot 3
	virtual char *vfunction13();	// slot 12
	virtual void vfunction17(int *param_1);	// slot 16
	// HYPOTHESIS: a member of this state (it takes this in ecx and lies among its functions);
	// the symbol table gives it no class.
	void fn_0048415d();
	// HYPOTHESIS: members too, called with this in ecx; the last two return a flag in al.
	void fn_00484102();
	void fn_004842eb();
	bool fn_00484447();
	bool fn_00484567();

	char m_0c[4];
	// 0x0048474f subtracts the saved tick and 0x00484768 updates the count.
	double field_10;
	int field_18;
	// The destructor destroys this value at 0x1c.
	tValueI<tString> field_1c;
	bool m_5c;
	bool m_5d;
	char field_5e[2];
	long field_60;
	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tState_Startup* scalar_deleting_destructor( unsigned char flags );
};

}

// FUNCTION: STARFLEETOP 0x004840fc
char *tState_Namespace_Startup::tState_Startup::vfunction13()
{
    return "startup";
}

// FUNCTION: STARFLEETOP 0x00484102
void tState_Namespace_Startup::tState_Startup::fn_00484102()
{
    if (!m_5c)
    {
        m_5c = true;
        for (int i = 0; i < 2; i++)
            fn_004d35e3(g_0084b490[i][0], g_0084b490[i][1], 0);
        fn_004d35ac(&field_1c, g_0084b4c0);
        fn_004d31ed(g_0084b4b8, 1, 0, 640, 480);
    }
}

// FUNCTION: STARFLEETOP 0x0048415d
void tState_Namespace_Startup::tState_Startup::fn_0048415d()
{
    if (m_5c && !m_5d)
    {
        m_5d = true;
        fn_004d32c4(g_0084b4b8);
        fn_004d31ed(g_0084b4bc, 1, 0, 640, 480);
    }
}

// FUNCTION: STARFLEETOP 0x00484197
bool tState_Namespace_Startup::tState_Startup::vfunction2()
{
    m_5d = false;
    m_5c = false;
    // 0x0046a755 returns the frame timer at 0x00c7c120.
    field_10 = static_cast<tFrameTimer *>(fn_0046a755())->mGetTick();
    field_18 = 5;
    field_60 = 0;
    if (fn_00529741(g_0096ecf8))
        field_18 = 0;

    fn_004d31ed("Intro640", 1, g_0084b4a0, 640, 480);
    fn_004d35ac(new tValueI<tString>, "VersionString");
    fn_004d35ac(new tValueI<tString>, "VersionStringShadow");
    tString version(gObject_0090b730.fn_0060ca77());
    fn_004d33d4(0x10003, version);
    fn_004d33d4(0x10004, version);
    return true;
}

// FUNCTION: STARFLEETOP 0x004842eb
void tState_Namespace_Startup::tState_Startup::fn_004842eb()
{
    if (m_5c)
    {
        m_5c = false;
        for (int i = 0; i < 2; i++)
            fn_004d35fa(g_0084b490[i][1]);
        fn_004d35bf(g_0084b4c0, false);
        if (m_5d)
            fn_004d32c4(g_0084b4bc);
        else
            fn_004d32c4(g_0084b4b8);
        m_5d = false;
    }
}

// FUNCTION: STARFLEETOP 0x00484340
bool tState_Namespace_Startup::tState_Startup::vfunction4()
{
    fn_004842eb();
    if (!g_p008cc580->vfunction5("Sound", "Disable", 0))
        fn_0050ebc4();
    g_0084b47c->vfunction28(g_p008cc580->vfunction5("Sound", "MaxChannels", 8));
    g_0084b47c->vfunction2(((tApplication *)fn_0040c28c())->fn_0069aa00());
    int globalVolume = g_p008cc580->vfunction5("Sound", "GlobalVolume", 100);
    int musicVolume = g_p008cc580->vfunction5("Sound", "MusicVolume", 50);
    int voiceVolume = g_p008cc580->vfunction5("Sound", "VoiceVolume", 50);
    g_0084b47c->vfunction17(globalVolume);
    g_0084b47c->vfunction24(musicVolume);
    g_0084b47c->vfunction19(voiceVolume);
    gObject_0096ed60.fn_0052be58();
    fn_004d3306((long)"Intro640");
    fn_004d35bf("VersionString", true);
    fn_004d35bf("VersionStringShadow", true);
    fn_0060d7c6();
    return true;
}

// HYPOTHESIS: checks the key typed into field_1c and stores it when it is good.
// FUNCTION: STARFLEETOP 0x00484447
bool tState_Namespace_Startup::tState_Startup::fn_00484447()
{
    fn_005d9b26_object key(g_009155f8);
    tString text = field_1c;
    text.mToUpper();
    key.fn_005d9bb8(text.mCharStr());
    if (key.m14)
    {
        // HYPOTHESIS: the original passes 2, which is not one of the HKEY constants.
        key.fn_005d9f33((HKEY)2);
        return true;
    }
    return false;
}

// The destructor is the compiler's own: the class declares none.
// FUNCTION: STARFLEETOP 0x0048452c ??1fn_005d9b26_object@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00484567
bool tState_Namespace_Startup::tState_Startup::fn_00484567()
{
    fn_005d9b26_object key(g_009155f8);
    bool found = false;
    key.fn_005d9ffe((HKEY)2);
    if (key.m14)
        found = true;
    return found;
}

// FUNCTION: STARFLEETOP 0x004845b3
void tState_Namespace_Startup::tState_Startup::vfunction3()
{
    if (g_00915660 == 1)
    {
        if (!g_p008cc580->vfunction5("Sound", "Disable", 0))
            fn_0050ebc4();
        g_0084b47c->vfunction28(g_p008cc580->vfunction5("Sound", "MaxChannels", 8));
        g_0084b47c->vfunction2(((tApplication *)fn_0040c28c())->fn_0069aa00());
        int globalVolume = g_p008cc580->vfunction5("Sound", "GlobalVolume", 100);
        int musicVolume = g_p008cc580->vfunction5("Sound", "MusicVolume", 50);
        int voiceVolume = g_p008cc580->vfunction5("Sound", "VoiceVolume", 50);
        g_0084b47c->vfunction17(globalVolume);
        g_0084b47c->vfunction24(musicVolume);
        g_0084b47c->vfunction19(voiceVolume);
    }
    else
        g_00915660++;

    if (g_0091565c)
        return;

    c_0046aa10_message msg;
    while (fn_0046aa10(&msg))
    {
        switch (msg.id)
        {
        case 0x10000:
            if (fn_00484447())
            {
                fn_004842eb();
                g_0091565c = true;
                ((tMyApp *)&g_00898c28)->vfunction24();
                g_0091565c = false;
                fn_00469e0c(g_0084b484);
                return;
            }
            fn_0048415d();
            break;
        case 0x105:
            while (fn_0046aa10(&msg))
                ;
            if (fn_00484567())
            {
                fn_00469e0c(g_0084b484);
                return;
            }
            fn_00484102();
            break;
        // The two bodies are written out: sharing one moves it after the 0x10000 case's.
        case 0x102:
            fn_0046aa58();
            return;
        case 0x10001:
            fn_0046aa58();
            return;
        }
    }

    double now = static_cast<tFrameTimer *>(fn_0046a755())->mGetTick();
    if (now - field_10 > 1000000.0)
    {
        field_10 = now;
        if (field_18 > 0)
            field_18--;
        if (field_18 == 0)
        {
            if (fn_00484567())
            {
                fn_00469e0c(g_0084b484);
                return;
            }
            fn_00484102();
        }
    }
}

// The linker shares this body with tState_Load's slot 14: its vtable holds the same address.
// FUNCTION: STARFLEETOP 0x00484799
void tState_Namespace_LoadSave::tState_Load::vfunction15(c_0046aa10_message *param_1)
{
    param_1->id = param_1->m_04 != 0x103 ? 0x105 : 0x102;
}

// FUNCTION: STARFLEETOP 0x004847b8
void tState_Namespace_Startup::tState_Startup::vfunction17(int *param_1)
{
    switch (*param_1)
    {
    case 3:
    case 5:
    case 7:
        *param_1 = 0x105;
        break;
    }
}

// HYPOTHESIS: a global at 0x00915590; its name is not known.
// FUNCTION: STARFLEETOP 0x004847f4
// FUNCTION: STARFLEETOP 0x004847e8
// FUNCTION: STARFLEETOP 0x004847de
tState_Namespace_Startup::tState_Startup g_00915590;

// The destructor is the compiler's own: the class declares none.
// FUNCTION: STARFLEETOP 0x004847fe ??1tState_Startup@tState_Namespace_Startup@@UAE@XZ

// HYPOTHESIS: a declared constructor with an empty body; the compiler's own would give the
// same code.
// FUNCTION: STARFLEETOP 0x00484851
tState_Namespace_Startup::tState_Startup::tState_Startup()
{
}

// FUNCTION: STARFLEETOP 0x004848a2
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tState_Namespace_Startup::tState_Startup* tState_Namespace_Startup::tState_Startup::scalar_deleting_destructor( unsigned char flags )
{
    this->tState_Startup::~tState_Startup();
    if( flags & 1 )
        ::operator delete( this );
    return this;
}
