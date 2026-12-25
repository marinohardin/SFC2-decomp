//	fn_005af141_object.h
//
//	The class whose search is 0x005af141, in unsorted/fn_005AF000.cpp.
//
#if !defined( fn_005af141_object_h )
#define fn_005af141_object_h

#include "unsorted/fn_005b69e9_element.h"
#include <vector>

// HYPOTHESIS: the owner of a vector of those at +0x84; the class is not identified.
class fn_005af141_object
{
public:
	bool fn_005af141( int value );

	int field_00[0x21];
	std::vector< fn_005b69e9_element > field_84;
};

#endif
