#pragma once

// HYPOTHESIS: a std::map tree's _Erase(node): the links are at +0 and +8, the value at +0xc and the
// nil node at +8 of the tree. Its class is not known.
struct fn_006dd800_Node
{
	fn_006dd800_Node* left;
	fn_006dd800_Node* parent;
	fn_006dd800_Node* right;
	char value[4];
};

class fn_006dd800_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd800_Node* field_8;
	void fn_006dd800(fn_006dd800_Node* node);
};
