#include "Common/Object.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/c_00447bbb.h"
#include "unsorted/tShip.h"
#include "unsorted/tStoresState.h"

// FUNCTION: STARFLEETOP 0x004455d7
tShipSystemMask::tShipSystemMask(long arg1, long arg2, long arg3, long arg4)
	: field_0xe4((c_00450e41 *) new tDamageState),
	  field_0xe8((tObject_00447415_limits *) new tStoresState),
	  field_0xec((tObject_0044715d_table *) new tOfficerList)
{
	field_0x4 = 0;
	field_0x5[0] = 0;
	field_0x88 = arg4;
	// HYPOTHESIS: 0x00447bbb is a member of this class; fn_00447000.cpp writes it on a view.
	((c_00447bbb *) this)->fn_00447bbb((c_00447bbb_arg *) arg1, (c_00447bbb_arg *) arg2,
		(c_00447bbb_arg *) arg3);
}

// FUNCTION: STARFLEETOP 0x004455bb
// FUNCTION: STARFLEETOP 0x004459be
tShipSystemMask::~tShipSystemMask()
{
	// HYPOTHESIS: the three parts have virtual destructors; their classes are declared only in
	// fn_00447000.cpp, so they are deleted here through tObject.
	if (field_0xe4)
	{
		delete (tObject *) field_0xe4;
		field_0xe4 = 0;
	}
	if (field_0xe8)
	{
		delete (tObject *) field_0xe8;
		field_0xe8 = 0;
	}
	if (field_0xec)
	{
		delete (tObject *) field_0xec;
		field_0xec = 0;
	}
}
