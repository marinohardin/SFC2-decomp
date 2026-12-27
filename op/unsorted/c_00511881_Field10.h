//	c_00511881_Field10.h: the object at +0x10 of tAIDroneOfficer, as 0x005115b9's unit reads it.
#ifndef c_00511881_Field10_h
#define c_00511881_Field10_h 1

#include "unsorted/tAIOfficer.h"

// HYPOTHESIS: a count used at +0x5c and a capacity at +0x60; 0x0052558c returns what is left.
struct c_00511881_Field10 : public tObject_00525270
{
	unsigned short fn_0052558c();

	char field_0x0[0x5c];
	int field_0x5c;
	unsigned short field_0x60;
};

#endif	// c_00511881_Field10_h
