#pragma once

// HYPOTHESIS: a std::map tree's _Erase(node), as 0x006dd800.
struct fn_006dd940_Node
{
	fn_006dd940_Node* left;
	fn_006dd940_Node* parent;
	fn_006dd940_Node* right;
	char value[4];
};

class fn_006dd940_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd940_Node* field_8;
	void fn_006dd940(fn_006dd940_Node* node);
};
