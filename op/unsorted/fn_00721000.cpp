// Unit:      unsorted/fn_00721000.cpp
// Functions: 0x00721040 to 0x00721ef0, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00721160 is not defined in a unit yet.
void fn_00721160();

// FUNCTION: STARFLEETOP 0x00721150
void fn_00721150()
{
	atexit(fn_00721160);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb8; its name is not known.
// FUNCTION: STARFLEETOP 0x00721190
// FUNCTION: STARFLEETOP 0x00721180
fn_0074d8ad_Object g_00c7fdb8;

#include <utility>
#include "Common/SmartPtr.h"

// HYPOTHESIS: only what the pair's symbol and its destructor need.
class tLanguageTag
{
public:
    enum eType { eType_0 };
    void AddRef();
    void Release();
};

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

// FUNCTION: STARFLEETOP 0x00721760
void fn_00721760_Tree::fn_00721760(fn_00721760_Node* node)
{
    for (fn_00721760_Node* y = node; y != field_8; node = y) {
        fn_00721760(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}
