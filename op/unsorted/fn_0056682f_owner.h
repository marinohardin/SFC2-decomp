//	unsorted/fn_0056682f_owner.h
//
//	The functions of this class are in unsorted/fn_005662EC.cpp.

#if !defined( fn_0056682f_owner_h )
#define fn_0056682f_owner_h

#include "unsorted/nAsyncDatabaseProcedure__tMoveRequest.h"

// HYPOTHESIS: a placeholder for nAsyncDatabaseProcedure::tMoveRequest, whose constructor
// registers 0x0056682f and whose members 0x00566837 uses; derived from it to reach them.
class fn_0056682f_owner : public nAsyncDatabaseProcedure::tMoveRequest
{
public:
	int fn_0056682f(int a1);
	int fn_00566837();
};

#endif
