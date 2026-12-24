// Unit:      unsorted/fn_0072B000.cpp
// Functions: 0x0072b0b0 to 0x0072bef0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the value the call at 0x0072a330 destroys; its class is not known.
struct fn_0072a330_Value
{
    void fn_0072a330();
};

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_0072b510_Node
{
    fn_0072b510_Node* left;
    fn_0072b510_Node* parent;
    fn_0072b510_Node* right;
    fn_0072a330_Value value;
};

class fn_0072b510_Tree
{
public:
    int field_0;
    int field_4;
    fn_0072b510_Node* field_8;
    void fn_0072b510(fn_0072b510_Node* node);
};

// FUNCTION: STARFLEETOP 0x0072b510
void fn_0072b510_Tree::fn_0072b510(fn_0072b510_Node* node)
{
    for (fn_0072b510_Node* y = node; y != field_8; node = y) {
        fn_0072b510(y->right);
        y = y->left;
        node->value.fn_0072a330();
        operator delete(node);
    }
}

// HYPOTHESIS: the value the call at 0x0072a340 destroys; its class is not known.
struct fn_0072a340_Value
{
    void fn_0072a340();
};

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_0072bba0_Node
{
    fn_0072bba0_Node* left;
    fn_0072bba0_Node* parent;
    fn_0072bba0_Node* right;
    fn_0072a340_Value value;
};

class fn_0072bba0_Tree
{
public:
    int field_0;
    int field_4;
    fn_0072bba0_Node* field_8;
    void fn_0072bba0(fn_0072bba0_Node* node);
};

// FUNCTION: STARFLEETOP 0x0072bba0
void fn_0072bba0_Tree::fn_0072bba0(fn_0072bba0_Node* node)
{
    for (fn_0072bba0_Node* y = node; y != field_8; node = y) {
        fn_0072bba0(y->right);
        y = y->left;
        node->value.fn_0072a340();
        operator delete(node);
    }
}
