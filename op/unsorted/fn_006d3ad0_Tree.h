#pragma once

#include "unsorted/fn_006dbc40_Value.h"

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_006d3ad0_Node
{
    fn_006d3ad0_Node* left;
    fn_006d3ad0_Node* parent;
    fn_006d3ad0_Node* right;
    fn_006dbc40_Value value;
};

class fn_006d3ad0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006d3ad0_Node* field_8;
    void fn_006d3ad0(fn_006d3ad0_Node* node);
};
