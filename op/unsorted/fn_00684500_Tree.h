#pragma once

#include <utility>
#include "Tiger/tstring.h"

// HYPOTHESIS: a std::map<tString, int> tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00684500_Node
{
    fn_00684500_Node* left;
    fn_00684500_Node* parent;
    fn_00684500_Node* right;
    std::pair<const tString, int> value;
};

class fn_00684500_Tree
{
public:
    int field_0;
    int field_4;
    fn_00684500_Node* field_8;
    void fn_00684500(fn_00684500_Node* node);
};
