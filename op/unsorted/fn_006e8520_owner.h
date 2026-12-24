#pragma once

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006e8520_node
{
	fn_006e8520_node* _Left;
	fn_006e8520_node* _Parent;
	fn_006e8520_node* _Right;
	char value[0x10];
	char _Color;
	char _Isnil;
};

class fn_006e8520_owner
{
public:
	void fn_006e8520();

	fn_006e8520_node* _Ptr;
};
