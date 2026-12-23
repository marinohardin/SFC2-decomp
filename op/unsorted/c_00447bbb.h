//	c_00447bbb.h: the view of tShipSystemMask that 0x00447bbb and 0x00447c21 are written on.

#ifndef c_00447bbb_h
#define c_00447bbb_h 1

#include "unsorted/c_004526cb.h"

class c_00450e41;
class c_004457b7;

// HYPOTHESIS: the class owning 0x00447bbb is not known; it holds three parts at 0xe4-0xec.
class c_00447bbb
{
public:
	void fn_00447bbb(c_00447bbb_arg *a, c_00447bbb_arg *b, c_00447bbb_arg *c);
	void fn_00447c21(c_00450e41 *a, c_004457b7 *b, c_004526cb *c);

	char field_0x0[0xe4];
	c_00450e41 *field_0xe4;
	c_004457b7 *field_0xe8;
	c_004526cb *field_0xec;
};

#endif	// c_00447bbb_h
