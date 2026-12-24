//	fn_005eb3c5_class.h: the pair of hexes a movement arrow is made from.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005eb3c5_class_h
#define fn_005eb3c5_class_h 1

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: 0x30 bytes on the stack of 0x005e4089, two tHexPoint at +0x4 and +0x18 destroyed
// on the way out; 0x005eb3c5 constructs it and 0x005eb407 tells whether it holds a move.
class fn_005eb3c5_class
{
public:
	fn_005eb3c5_class();
	// HYPOTHESIS: 0x005eb37e takes the four members' values in member order (0x005e7d80, 0x005e81db).
	fn_005eb3c5_class( int param_1, const tHexPoint& param_2, const tHexPoint& param_3, int param_4 );
	~fn_005eb3c5_class();
	bool fn_005eb407();

	int field_0;
	tHexPoint field_4;
	tHexPoint field_18;
	int field_2c;
};

#endif	// fn_005eb3c5_class_h
