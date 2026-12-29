//	fn_005ab63a_owner.h
//
//	The callback at 0x005ab63a, which the constructor at 0x005ab5a5 registers.
//
#if !defined( fn_005ab63a_owner_h )
#define fn_005ab63a_owner_h

#include "Switch/AsyncProcedure.h"

class tMapCtlrS;

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005ab63a_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005ab63a( int param_1 );

	char	pad44[4];
	// HYPOTHESIS: the map controller, by the function 0x005ab63a calls on it.
	tMapCtlrS	*m_48;
};

#endif
