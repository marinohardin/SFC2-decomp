#pragma once

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dc4c0_node
{
	fn_006dc4c0_node* _Left;
	fn_006dc4c0_node* _Parent;
	fn_006dc4c0_node* _Right;
	char value[0x20];
	char _Color;
	char _Isnil;
};

class fn_006dc4c0_owner
{
public:
	void fn_006dc4c0();

	fn_006dc4c0_node* _Ptr;
};
