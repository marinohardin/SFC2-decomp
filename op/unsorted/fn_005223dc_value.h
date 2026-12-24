#ifndef fn_005223dc_value_h
#define fn_005223dc_value_h 1

#include "unsorted/fn_00522441_vector.h"
#include "unsorted/fn_00571b81_vector.h"

// HYPOTHESIS: the 0x38-byte list value; its one-argument constructor, at 0x005223dc, copies
// another value.
struct fn_005223dc_value
{
	int field_0;
	int field_4;
	int field_8;
	fn_00522441_vector field_c;
	int field_1c;
	int field_20;
	int field_24;
	fn_00571b81_vector field_28;
	// HYPOTHESIS: the argument is the address of the value to copy; 0x005223af passes it as an int.
	fn_005223dc_value(int arg);
};

#endif
