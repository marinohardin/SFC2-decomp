// Unit:      unsorted/fn_006F98A0.cpp
// Functions: 0x006f98a0 to 0x006f9f40, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <utility>
#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_006f9eb0_Node
{
    fn_006f9eb0_Node* left;
    fn_006f9eb0_Node* parent;
    fn_006f9eb0_Node* right;
    std::pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo> value;
};

class fn_006f9eb0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006f9eb0_Node* field_8;
    void fn_006f9eb0(fn_006f9eb0_Node* node);
};

// FUNCTION: STARFLEETOP 0x006f9eb0
void fn_006f9eb0_Tree::fn_006f9eb0(fn_006f9eb0_Node* node)
{
    for (fn_006f9eb0_Node* y = node; y != field_8; node = y) {
        fn_006f9eb0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

typedef nDataStore::tStreamable::iObjectIDInfoLookup::_Imp fn_006f9ef0_tree;

// The library's step forward (<xtree>), written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f9ef0
template<> void fn_006f9ef0_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}
