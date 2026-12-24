//	fn_005eab05_value.h: the value the map panel's queue of moves holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005eab05_value_h
#define fn_005eab05_value_h 1

#include "unsorted/tTree_005ea4a1.h"

// HYPOTHESIS: a 0x30-byte value, an int, two tHexPoints (as fn_005eaa3f_point) and an int, whose
// member-wise copy constructor is held out of line at 0x005eab05; its type is not identified.
class fn_005eab05_value {
public:
	fn_005eab05_value( const fn_005eab05_value& other );

	int m_00;
	fn_005eaa3f_point m_04;
	fn_005eaa3f_point m_18;
	int m_2c;
};

#endif // fn_005eab05_value_h
