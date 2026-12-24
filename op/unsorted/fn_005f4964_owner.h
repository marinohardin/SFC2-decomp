//	unsorted/fn_005f4964_owner.h
//
//	Declared for unsorted/fn_005F4964.cpp and the supply dock's kUpdateStoresResponse constructor.

#if !defined( fn_005f4964_owner_h )
#define fn_005f4964_owner_h

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005f4964_target
{
public:
	void fn_005f6615();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f4964_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f4964( int param_1 );

	fn_005f4964_target	*m_44;
};

#endif
