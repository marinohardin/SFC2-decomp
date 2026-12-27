//	fn_0068e4e0.h: the element destructor's class, shared by the units of 0x0068e4e0 and 0x0068f050.

#if !defined( fn_0068e4e0_h )
#define fn_0068e4e0_h

#include "Tiger/tstring.h"

// HYPOTHESIS: a vector of 0x54-byte elements whose destructor is 0x0068e4e0; not identified. It is
// laid out as fn_0068ef40_Element (unsorted/tDrawHTML.h).
class fn_0068e4e0
{
public:
	~fn_0068e4e0();
	tString	field_00;
	tString	field_28;
	int	field_50;
};

#endif
