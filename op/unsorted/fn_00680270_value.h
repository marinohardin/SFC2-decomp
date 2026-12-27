//	fn_00680270_value.h
//
//	The storage of a script variable.
//
#if !defined( fn_00680270_value_h )
#define fn_00680270_value_h

#include "Tiger/tstring.h"

// HYPOTHESIS: the same storage as fn_00680420_value with its two strings, as 0x00680270 makes it:
// the name first, the text of kind 7 at +0x30.
struct fn_00680270_value
{
	fn_00680270_value() { field_28 = 0; field_2c = 0; }
	~fn_00680270_value();

	tString	field_00;
	int	field_28;
	int	field_2c;
	tString	field_30;
};

#endif
