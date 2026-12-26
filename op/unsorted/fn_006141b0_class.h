#ifndef fn_006141b0_class_h
#define fn_006141b0_class_h 1

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: a class with three of the short strings; the symbol table calls it twVolume, a name
// another class in Tiger/tFSSession.h has. The other members are not recovered.
class fn_006141b0_class
{
public:
	~fn_006141b0_class();

	char			m00[0x04];
	fn_0060f640_str	m04;
	fn_0060f640_str	m10;
	char			m1c[0x28 - 0x1c];
	fn_0060f640_str	m28;
};

#endif	// fn_006141b0_class_h
