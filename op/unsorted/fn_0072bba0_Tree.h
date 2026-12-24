#pragma once

// HYPOTHESIS: the value the call at 0x0072a340 destroys; its class is not known.
struct fn_0072a340_Value
{
    void fn_0072a340();

    char pad[0x34]; // HYPOTHESIS: the size, from the node's colour byte at +0x40
};

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_0072bba0_Node
{
    fn_0072bba0_Node* left;
    fn_0072bba0_Node* parent;
    fn_0072bba0_Node* right;
    fn_0072a340_Value value;
};

// The head at +4 and the size at +0x10 are read by the tree's destructor (0x0072d270).
class fn_0072bba0_Tree
{
public:
    int field_0;
    fn_0072bba0_Node* field_4;
    fn_0072bba0_Node* field_8;
    int field_c;
    int field_10;
    void fn_0072bba0(fn_0072bba0_Node* node);
};
