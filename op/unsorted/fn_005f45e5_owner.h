//	unsorted/fn_005f45e5_owner.h
//
//	Declared for unsorted/fn_005F45E5.cpp and the supply dock's kCharacterChanged constructor.

#if !defined( fn_005f45e5_owner_h )
#define fn_005f45e5_owner_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005f45e5_target
{
public:
	void fn_005f6693();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f45e5_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f45e5( int param_1 );

	fn_005f45e5_target	*m_44;
};

#endif
