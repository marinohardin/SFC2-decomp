// Unit:      unsorted/fn_00706000.cpp
// Functions: 0x00706010 to 0x00706fe0, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <utility>
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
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

// FUNCTION: STARFLEETOP 0x00706890
void fn_00706890_Tree::fn_00706890(fn_00706890_Node* node)
{
    for (fn_00706890_Node* y = node; y != field_8; node = y) {
        fn_00706890(y->right);
        y = y->left;
        node->value.~fn_00571ade_pair();
        operator delete(node);
    }
}

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00706fa0_Node
{
    fn_00706fa0_Node* left;
    fn_00706fa0_Node* parent;
    fn_00706fa0_Node* right;
    std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> value;
};

class fn_00706fa0_Tree
{
public:
    int field_0;
    int field_4;
    fn_00706fa0_Node* field_8;
    void fn_00706fa0(fn_00706fa0_Node* node);
};

// FUNCTION: STARFLEETOP 0x00706fa0
void fn_00706fa0_Tree::fn_00706fa0(fn_00706fa0_Node* node)
{
    for (fn_00706fa0_Node* y = node; y != field_8; node = y) {
        fn_00706fa0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}
