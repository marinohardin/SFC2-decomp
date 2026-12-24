// Unit:      unsorted/fn_006D3000.cpp
// Functions: 0x006d31e0 to 0x006d3e00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the value the call at 0x006dbc40 destroys; its class is not known.
struct fn_006dbc40_Value
{
    void fn_006dbc40();
};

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

// FUNCTION: STARFLEETOP 0x006d3ad0
void fn_006d3ad0_Tree::fn_006d3ad0(fn_006d3ad0_Node* node)
{
    for (fn_006d3ad0_Node* y = node; y != field_8; node = y) {
        fn_006d3ad0(y->right);
        y = y->left;
        node->value.fn_006dbc40();
        operator delete(node);
    }
}

// HYPOTHESIS: the value the call at 0x006d6200 destroys; its class is not known.
struct fn_006d6200_Value
{
    void fn_006d6200();
};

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

// FUNCTION: STARFLEETOP 0x006d3dc0
void fn_006d3dc0_Tree::fn_006d3dc0(fn_006d3dc0_Node* node)
{
    for (fn_006d3dc0_Node* y = node; y != field_8; node = y) {
        fn_006d3dc0(y->right);
        y = y->left;
        node->value.fn_006d6200();
        operator delete(node);
    }
}
