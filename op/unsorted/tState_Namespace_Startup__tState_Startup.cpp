// Unit:      unsorted/tState_Namespace_Startup__tState_Startup.cpp
// Functions: 0x004840fc to 0x004848a2, 17 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/tValueI.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the two names the function at 0x0048415d hands on (the control's and the error
// dialog's).
extern char *g_0084b4b8;
extern char *g_0084b4bc;

// Two control ID/name pairs followed by 0x7fffffff and a null pointer.
extern char g_0084b4a0[];
extern char g_0096ecf8[];
void *fn_0046a755();
char __fastcall fn_00529741(char *data);
void fn_004d33d4(long id, tString text);

// HYPOTHESIS: tState_Namespace_Startup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Startup { class tState_Startup : public tGameState
{
public:
	virtual bool vfunction2();	// slot 1
	virtual char *vfunction13();	// slot 12
	virtual void vfunction17(int *param_1);	// slot 16
	// HYPOTHESIS: a member of this state (it takes this in ecx and lies among its functions);
	// the symbol table gives it no class.
	void fn_0048415d();

	char m_0c[4];
	// 0x0048474f subtracts the saved tick and 0x00484768 updates the count.
	double field_10;
	int field_18;
	char field_1c[0x5c - 0x1c];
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
