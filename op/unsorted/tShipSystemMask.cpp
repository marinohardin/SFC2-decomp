#include "Common/Object.h"
#include "unsorted/tShipSystemMask.h"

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
