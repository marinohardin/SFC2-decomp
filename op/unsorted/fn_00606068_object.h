//	fn_00606068_object.h: the map whose insert is 0x00606068, and the insert's result.

#ifndef fn_00606068_object_h
#define fn_00606068_object_h 1

#include "unsorted/tObject_00479331.h"

// HYPOTHESIS: the result of the tree insert, as std::map::insert returns it.
struct fn_00606068_result
{
	fn_00606068_result(const fn_00479331_iterator& a, const bool& b) : first(a), second(b) {}
	fn_00479331_iterator first;
	bool second;
};

// HYPOTHESIS: a map's insert for two 4-byte types, as 0x0060a9f6; the owner is not known.
class fn_00606068_object
{
public:
	fn_00606068_result fn_00606068(const fn_00479331_value& value);
};

#endif	// fn_00606068_object_h
