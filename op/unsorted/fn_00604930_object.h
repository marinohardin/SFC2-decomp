//	fn_00604930_object.h: the object 0x00604930 destroys, whose unit is unsorted/fn_00604930.cpp.

#ifndef fn_00604930_object_h
#define fn_00604930_object_h 1

#include <string>

// HYPOTHESIS: two strings at +0x04 and +0x14; the first four bytes are not destroyed.
class fn_00604930_object
{
public:
	~fn_00604930_object();

	long m00;
	std::string m04;
	std::string m14;
};

#endif // fn_00604930_object_h
