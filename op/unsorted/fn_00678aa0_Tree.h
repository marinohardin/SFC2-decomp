//	fn_00678aa0_Tree.h: the tree whose _Erase is STARFLEETOP 0x00678aa0, shared by the destructor at 0x00679a30.

#ifndef fn_00678aa0_Tree_h
#define fn_00678aa0_Tree_h

#pragma once

#include <utility>

#include "Tiger/tstring.h"

// HYPOTHESIS: the original is a std::map<tString, int> tree's Erase(node); the node holds
// the string at +0xc, the nil node is at +8 of the tree.
struct fn_00678aa0_Node
{
    fn_00678aa0_Node* left;
    fn_00678aa0_Node* parent;
    fn_00678aa0_Node* right;
    std::pair<const tString, int> value;
};

class fn_00678aa0_Tree
{
public:
    int field_0;
    int field_4;
    fn_00678aa0_Node* field_8;
    void fn_00678aa0(fn_00678aa0_Node* node);
};

#endif
