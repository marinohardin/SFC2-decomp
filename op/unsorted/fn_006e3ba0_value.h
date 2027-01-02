//	fn_006e3ba0_value.h: the value of the timer table's first tree, as its callers build it.

#if !defined( fn_006e3ba0_value_h )
#define fn_006e3ba0_value_h

class tObject_006dbc40;

// HYPOTHESIS: the value of the first tree, fn_0060ac82_tree::node::value, whose constructor
// (0x006e3ba0) is called out of line by its callers.
struct fn_006e3ba0_value
{
	fn_006e3ba0_value(const unsigned long& _V1, tObject_006dbc40* const& _V2);

	unsigned long first;
	tObject_006dbc40* second;
};

#endif
