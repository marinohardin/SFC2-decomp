//	fn_005ab63a_owner.h
//
//	The callback at 0x005ab63a, which the constructor at 0x005ab5a5 registers.
//
#if !defined( fn_005ab63a_owner_h )
#define fn_005ab63a_owner_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005ab63a_target
{
public:
	void fn_005ba488();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005ab63a_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005ab63a( int param_1 );

	char	pad44[4];
	fn_005ab63a_target	*m_48;
};

#endif
