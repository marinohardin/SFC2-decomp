//	tState_Namespace_Academy__tState_Academy.cpp: tState_Namespace_Academy::tState_Academy.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"

void fn_0045d54c();
// HYPOTHESIS: a global whose address is passed to fn_004d31ed; its type is not known.
extern char g_00843980[];

namespace tState_Namespace_Academy
{

class tState_Academy : public tGameState
{
public:
	virtual bool vfunction2();
	virtual char *vfunction13();
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_0045d652();
};

// FUNCTION: STARFLEETOP 0x0045d618
char *tState_Academy::vfunction13()
{
	return "Academy";
}

// FUNCTION: STARFLEETOP 0x0045d61e
bool tState_Academy::vfunction2()
{
	fn_0045d54c();
	fn_004d31ed( vfunction13(), 1, g_00843980, 640, 480 );
	fn_0045d652();
	return true;
}

}	// namespace tState_Namespace_Academy
