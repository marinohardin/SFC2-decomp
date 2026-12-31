//	fn_006d3dc0_Tree.h: the tree whose subtree erase is 0x006d3dc0 (unsorted/fn_006D3000.cpp).
// Evidence:  calls (original class unknown)

#ifndef fn_006d3dc0_Tree_h
#define fn_006d3dc0_Tree_h 1

#include "unsorted/fn_006d6200_Value.h"

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_006d3dc0_Node
{
    fn_006d3dc0_Node* left;
    fn_006d3dc0_Node* parent;
    fn_006d3dc0_Node* right;
    fn_006d6200_Value value;
};

class fn_006d3dc0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006d3dc0_Node* field_8;
    void fn_006d3dc0(fn_006d3dc0_Node* node);
};

#endif	// fn_006d3dc0_Tree_h
