//	fn_006786d0_Tree.h: the tree whose _Erase is STARFLEETOP 0x006786d0, shared by the destructor at 0x006780a0.

#ifndef fn_006786d0_Tree_h
#define fn_006786d0_Tree_h

// HYPOTHESIS: the original is a std::map tree's Erase(node); node links are left at +0 and
// right at +8, the nil node is at +8 of the tree.
struct fn_006786d0_Node
{
    fn_006786d0_Node* left;
    fn_006786d0_Node* parent;
    fn_006786d0_Node* right;
};

class fn_006786d0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006786d0_Node* field_8;
    void fn_006786d0(fn_006786d0_Node* node);
    fn_006786d0_Node* Nil() { return field_8; }
};

#endif // fn_006786d0_Tree_h
