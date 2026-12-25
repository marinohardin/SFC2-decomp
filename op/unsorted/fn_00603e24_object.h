//	fn_00603e24_object.h: the vector seen through 0x00603e24, whose unit is unsorted/fn_00603000.cpp.

#ifndef fn_00603e24_object_h
#define fn_00603e24_object_h 1

#include "Common/BaseTypes.h"

// HYPOTHESIS: the target of a forwarding call with a leading constant 1; its class is not known.
class fn_00603ef0_target;

void __stdcall fn_00603ef0( fn_00603ef0_target* target, int flag, int arg );

class fn_00603e24_object
{
public:
	void fn_00603e24( int arg );

	int8u				field_00[8];
	fn_00603ef0_target*	field_08;
};

#endif // fn_00603e24_object_h
