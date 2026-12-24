// Unit:      unsorted/fn_00684000.cpp
// Functions: 0x00684120 to 0x00684d30, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <utility>
#include "Tiger/tstring.h"

// HYPOTHESIS: a std::map<tString, int> tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_00684500_Node
{
    fn_00684500_Node* left;
    fn_00684500_Node* parent;
    fn_00684500_Node* right;
    std::pair<const tString, int> value;
};

class fn_00684500_Tree
{
public:
    int field_0;
    int field_4;
    fn_00684500_Node* field_8;
    void fn_00684500(fn_00684500_Node* node);
};

// FUNCTION: STARFLEETOP 0x00684500
void fn_00684500_Tree::fn_00684500(fn_00684500_Node* node)
{
    for (fn_00684500_Node* y = node; y != field_8; node = y) {
        fn_00684500(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

// HYPOTHESIS: the class is unknown; it holds a std::pair<const tString, int> at +0.
class fn_006848e0_object
{
public:
	std::pair<const tString, int> value;
	fn_006848e0_object *fn_006848e0( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006848e0
fn_006848e0_object *fn_006848e0_object::fn_006848e0( unsigned char flags )
{
	value.~pair();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
