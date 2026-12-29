//	fn_006ef120_object.h: the key that turns bytes into a new block.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ef120_object_h
#define fn_006ef120_object_h 1

#include "unsorted/fn_006ed560_object.h"

// HYPOTHESIS: a key that turns bytes into a new block; only this function is known.
// Its members are those of fn_006eed00_Object, by what the function does with them.
class fn_006ef120_object
{
public:
	fn_006ee3d0_result fn_006ef120( const unsigned char* data, int size );
};

#endif	// fn_006ef120_object_h
