//	fn_00682e90_Tree.h: the tree whose _Erase is STARFLEETOP 0x00682e90, shared by the destructor of the map at 0x00c692d8.

#ifndef fn_00682e90_Tree_h
#define fn_00682e90_Tree_h

// HYPOTHESIS: a std::map tree's Erase(node), as at 0x006786d0: left at +0, right at +8, and the
// nil node at +8 of the tree.
struct fn_00682e90_Node
{
    fn_00682e90_Node* left;
    fn_00682e90_Node* parent;
    fn_00682e90_Node* right;
};

class fn_00682e90_Tree
{
public:
    int field_0;
    int field_4;
    fn_00682e90_Node* field_8;
    void fn_00682e90(fn_00682e90_Node* node);
    fn_00682e90_Node* Nil() { return field_8; }
};

#endif // fn_00682e90_Tree_h
