// Unit:      unsorted/fn_00682000.cpp
// Functions: 0x00682a40 to 0x00682ed0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_00680270_value.h"

// The destructor is inline in unsorted/tInterpreter.h; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x00682b30
fn_00680270_value::~fn_00680270_value()
{
}

// FUNCTION: STARFLEETOP 0x00682bf0
void* tInterpreter::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tInterpreter::~tInterpreter();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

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

// FUNCTION: STARFLEETOP 0x00682e90
void fn_00682e90_Tree::fn_00682e90(fn_00682e90_Node* node)
{
    for (fn_00682e90_Node* y = node; y != Nil(); node = y) {
        fn_00682e90(y->right);
        y = y->left;
        operator delete(node);
    }
}
