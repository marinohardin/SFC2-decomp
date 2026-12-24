//	fn_0046305c_object.h: the block queue 0x0046305c appends to.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046305c_object_h
#define fn_0046305c_object_h 1

#include "unsorted/fn_0045e01d_object.h"

// HYPOTHESIS: the queue of 0x0045e01d with its value count after the first index; 0x0046305c is
// its push_back, a copy of 0x005f7a6a. The class and the value's type are not identified.
class fn_0046305c_object : public fn_0045e01d_object
{
public:
	void fn_0046305c( const int& value );

	unsigned int field_10; // HYPOTHESIS: the number of values
};

#endif
