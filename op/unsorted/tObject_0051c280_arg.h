//	tObject_0051c280_arg.h: the request a captain hands to 0x0051c280.
// Evidence:  0x0051f559, 0x0051f602 and 0x0051c2a0 (original name and file unknown)

#ifndef tObject_0051c280_arg_h
#define tObject_0051c280_arg_h 1

#include "unsorted/tEntity.h"

// HYPOTHESIS: three values 0x0051f559 hands to 0x0051c280 of the object 0x00523574 returns:
// 0, the ship ID and the captain's own ID; the fourth word is not set. 0x0051f602 hands 1 with
// a target's ID and its order's value at 0x35c0 as well.
struct tObject_0051c280_arg
{
	int field_0x0;                          // +0x0
	int field_0x4;                          // +0x4
	tID field_0x8;                          // +0x8
	int field_0xc;                          // +0xc
	int field_0x10;                         // +0x10
};

#endif	// tObject_0051c280_arg_h
