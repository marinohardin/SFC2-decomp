//	unsorted/fn_005f4706_owner.h
//
//	Declared for unsorted/fn_005F4706.cpp and the supply dock's kRepairShipsResponse constructor.

#if !defined( fn_005f4706_owner_h )
#define fn_005f4706_owner_h

#include "Switch/AsyncProcedure.h"
#include "Common/Thread/Optex.h"

namespace nSwitch { class tSwitch; }

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005f4706_target
{
public:
	void fn_005f6615();

	// HYPOTHESIS: the offsets 0x005f6615 reads.
	int8u				field_00[0xb8];
	tOptex				field_b8;
	nSwitch::tSwitch*	field_cc;
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f4706_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f4706( int param_1 );

	fn_005f4706_target	*m_44;
};

#endif
