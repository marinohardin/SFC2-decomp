#include <map>
#include <vector>
#include <utility>
#include "Tiger/tstring.h"
#define fn_00678270_cpp	// tAsset.h: the members of c_00678500
#include "unsorted/tAsset.h"

// FUNCTION: STARFLEETOP 0x00678500
c_00678500::c_00678500()
{
    field_24 = 0;
}

// HYPOTHESIS: the original is an instantiated std::vector<tString> member (its clear-and-free
// code); written here as a plain class because the annotation cannot sit on a template member.
class fn_006785c0_StringVector
{
public:
    int field_0;
    std::pair<const tString, int>* field_4;
    std::pair<const tString, int>* field_8;
    std::pair<const tString, int>* field_C;
    void fn_006785c0();
};

// FUNCTION: STARFLEETOP 0x006785c0
void fn_006785c0_StringVector::fn_006785c0()
{
    std::pair<const tString, int>* end = field_8;
    for (std::pair<const tString, int>* p = field_4; p != end; p = (std::pair<const tString, int>*)((char*)p + 0x30))
        p->~pair();
    operator delete(field_4);
    field_C = field_8 = field_4 = 0;
}

// HYPOTHESIS: the original is the clear-and-free teardown of a tree whose layout (head at +4,
// nil at +8, size at +0x10) the standard map here does not have; this is a placeholder attempt.
class fn_00678600_Tree
{
public:
    int field_0;
    int field_4;
    int field_8;
    int field_C;
    int field_10;
    ~fn_00678600_Tree();
};

// FUNCTION: STARFLEETOP 0x00678600
fn_00678600_Tree::~fn_00678600_Tree()
{
    operator delete((void *)field_4);
    field_4 = 0;
    field_10 = 0;
    operator delete((void *)field_8);
    field_8 = 0;
}

#include "unsorted/fn_006786d0_Tree.h"


















// FUNCTION: STARFLEETOP 0x006786d0
void fn_006786d0_Tree::fn_006786d0(fn_006786d0_Node* node)
{
    for (fn_006786d0_Node* y = node; y != Nil(); node = y) {
        fn_006786d0(y->right);
        y = y->left;
        operator delete(node);
    }
}

#include "unsorted/fn_00678aa0_Tree.h"


















// FUNCTION: STARFLEETOP 0x00678aa0
void fn_00678aa0_Tree::fn_00678aa0(fn_00678aa0_Node* node)
{
    for (fn_00678aa0_Node* y = node; y != field_8; node = y) {
        fn_00678aa0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}
