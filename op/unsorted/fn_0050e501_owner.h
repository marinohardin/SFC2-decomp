#if !defined( fn_0050e501_owner_h )
#define fn_0050e501_owner_h

#include "unsorted/fn_0050e501_node.h"

// HYPOTHESIS: the holder of the chains in op/unsorted/fn_0050E501.cpp; the class is unknown.
class fn_0050e501_owner
{
public:
	void fn_0050e501();
	// It does not read its own object, but its caller (0x0050e0fa) still loads ecx with one, so it
	// is a member and not a free function.
	void fn_0050e524( fn_0050e501_owner* owner, fn_0050e501_node* node, bool atBack );

	fn_0050e501_node* head;
	fn_0050e501_node* front;
	fn_0050e501_node* back;
};

#endif
