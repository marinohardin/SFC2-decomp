// Unit:      unsorted/tState_Namespace_Medals__tState_Medals.cpp
// Functions: 0x0046c691 to 0x0046d036, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/tApplication.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tVisObject.h"

class fn_004d3ef7_object;

// Defined in unsorted/fn_004D3143.cpp; no header declares it.
fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );

// HYPOTHESIS: a global whose address is passed as fn_004d3232's last argument.
extern char g_00846e50[];

namespace tState_Namespace_Medals
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slots and members
// recovered here are declared.
class tState_Medals : public tGameState
{
public:
	tState_Medals();
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *msg );	// slot 14
	void fn_0046ca2f(long param_1, long param_2);

	char pad_0c[0x14 - 0x0c];
	int m_14;
	int m_18;
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x0046c691
char *tState_Medals::vfunction13()
{
	return "Medals";
}

// HYPOTHESIS: the object fn_004d3232 returns is a tObjBase, and m_14 and m_18 are the offset
// applied to it. This is a member of tState_Medals: it calls slot 12 on its own this.
// FUNCTION: STARFLEETOP 0x0046ca2f
void tState_Medals::fn_0046ca2f(long param_1, long param_2)
{
	tObjBase *obj = (tObjBase *)fn_004d3232(param_1, param_2, 0, (long)vfunction13(), (long)g_00846e50);
	if (obj != 0)
	{
		obj->fn_0067cd70(m_14, m_18);
	}
}

// FUNCTION: STARFLEETOP 0x0046cbca
void tState_Medals::vfunction15( c_0046aa10_message *msg )
{
	switch ( msg->m_04 )
	{
	case 0x102:
	case 0x103:
		msg->id = 0x104;
		break;
	case 0x105:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10000;
		break;
	case 0x106:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10001;
		break;
	case 0x10d:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10002;
		break;
	case 0x10e:
		if ( g_p008cc580->vfunction5( "Debug", "DebugKeys", 0 ) )
			msg->id = 0x10003;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0046d011
tState_Medals g_0090e1d8;

// FUNCTION: STARFLEETOP 0x0046d036
tState_Medals::tState_Medals() : tGameState()
{
}

}
