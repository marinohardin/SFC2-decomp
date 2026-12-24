#pragma once

#include <utility>
#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00721760_Node
{
    fn_00721760_Node* left;
    fn_00721760_Node* parent;
    fn_00721760_Node* right;
    std::pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> > value;
};

class fn_00721760_Tree
{
public:
    int field_0;
    int field_4;
    fn_00721760_Node* field_8;
    void fn_00721760(fn_00721760_Node* node);
};
