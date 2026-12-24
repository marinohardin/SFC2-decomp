//	unsorted/fn_005c5e5a_owner.h
//
//	The function of this class is in unsorted/fn_005C5E5A.cpp.

#if !defined( fn_005c5e5a_owner_h )
#define fn_005c5e5a_owner_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005c5e5a_target
{
public:
	void fn_005c6f12();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005c5e5a_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005c5e5a( int param_1 );

	fn_005c5e5a_target	*m_44;
};

#endif
