//	unsorted/fn_005f4964_owner.h
//
//	Declared for unsorted/fn_005F4964.cpp and the supply dock's kUpdateStoresResponse constructor.

#if !defined( fn_005f4964_owner_h )
#define fn_005f4964_owner_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_005f4706_owner.h"

// The same function (0x005f6615) as the kRepairShipsResponse callback calls, so the same class.
typedef fn_005f4706_target fn_005f4964_target;

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f4964_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f4964( int param_1 );

	fn_005f4964_target	*m_44;
};

#endif
