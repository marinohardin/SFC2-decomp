//	tState_Namespace_Academy__tState_Academy.cpp: tState_Namespace_Academy::tState_Academy.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/c_0046aa10_msg.h"

void fn_0045d54c();
// HYPOTHESIS: a free function; the bytes of its caller would be the same for a member.
void fn_0045d5d6();
// HYPOTHESIS: a global whose address is passed to fn_004d31ed; its type is not known.
extern char g_00843980[];

namespace tState_Namespace_Academy
{

class tState_Academy : public tGameState
{
public:
	tState_Academy();
	virtual bool vfunction2();
	virtual bool vfunction4();
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *param_1);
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

// FUNCTION: STARFLEETOP 0x0045d7aa
bool tState_Academy::vfunction4()
{
	fn_0045d5d6();
	fn_004d32c4( vfunction13() );
	return true;
}

// FUNCTION: STARFLEETOP 0x0045d870
void tState_Academy::vfunction15( c_0046aa10_message *param_1 )
{
	switch ( param_1->m_04 )
	{
	case 0x102:
	case 0x103:
		param_1->id = 0x104;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0045d8b8
tState_Academy::tState_Academy() : tGameState()
{
}

}	// namespace tState_Namespace_Academy
