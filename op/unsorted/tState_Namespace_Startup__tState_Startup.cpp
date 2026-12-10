// Unit:      unsorted/tState_Namespace_Startup__tState_Startup.cpp
// Functions: 0x004840fc to 0x004848a2, 17 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the two names the function at 0x0048415d hands on (the control's and the error
// dialog's).
extern char *g_0084b4b8;
extern char *g_0084b4bc;

// HYPOTHESIS: tState_Namespace_Startup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Startup { class tState_Startup : public tGameState
{
public:
	virtual char *vfunction13();	// slot 12
	virtual void vfunction17(int *param_1);	// slot 16
	// HYPOTHESIS: a member of this state (it takes this in ecx and lies among its functions);
	// the symbol table gives it no class.
	void fn_0048415d();

	// HYPOTHESIS: the members between tGameState's and the two flags are not known.
	char m_0c[0x50];
	bool m_5c;
	bool m_5d;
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
