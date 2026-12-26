//	fn_00706890_Tree.h: the tree whose subtree erase is STARFLEETOP 0x00706890.

#ifndef fn_00706890_Tree_h
#define fn_00706890_Tree_h

#include "unsorted/fn_00571ade_pair.h"

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00706890_Node
{
    fn_00706890_Node* left;
    fn_00706890_Node* parent;
    fn_00706890_Node* right;
    fn_00571ade_pair value;
};

class fn_00706890_Tree
{
public:
    int field_0;
    int field_4;
    fn_00706890_Node* field_8;
    void fn_00706890(fn_00706890_Node* node);
};

#endif // fn_00706890_Tree_h
