#if !defined( fn_005a9959_object_h )
#define fn_005a9959_object_h

#include <vector>
#include "unsorted/tHexPoint.h"

// MATCH-ONLY: 0x005a9959 is the assignment of std::vector< tHexPoint > (unsorted/fn_005A9544.cpp).
// Its two callers (0x005a98e1, 0x005bbc61) were written before that was known; this class passes
// their call on to the assignment.
class fn_005a9959_object
{
public:
	void fn_005a9959( int value )
	{
		*(std::vector< tHexPoint >*)this = *(const std::vector< tHexPoint >*)value;
	}
};

#endif
