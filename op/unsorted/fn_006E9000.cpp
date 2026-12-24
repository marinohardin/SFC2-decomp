// Unit:      unsorted/fn_006E9000.cpp
// Functions: 0x006e9190 to 0x006e9b60, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: the class is not known; this is its scalar deleting destructor, written as a member.
class fn_006e9b10_object
{
public:
	void *fn_006e9b10( unsigned int flags );
	void fn_006e9290();
};

// HYPOTHESIS: a std::map tree's _Erase(node): the links are at +0 and +8, the value at +0xc and the
// nil node at +8 of the tree. Its class is not known.
struct fn_006e9a80_Node
{
	fn_006e9a80_Node* left;
	fn_006e9a80_Node* parent;
	fn_006e9a80_Node* right;
	char value[4];
};

class fn_006e9a80_Tree
{
public:
	int field_0;
	int field_4;
	fn_006e9a80_Node* field_8;
	void fn_006e9a80(fn_006e9a80_Node* node);
};

// FUNCTION: STARFLEETOP 0x006e9a80
void fn_006e9a80_Tree::fn_006e9a80(fn_006e9a80_Node* node)
{
	for (fn_006e9a80_Node* y = node; y != field_8; node = y) {
		fn_006e9a80(y->right);
		y = y->left;
		((fn_006e9b10_object*)node->value)->fn_006e9290();
		operator delete(node);
	}
}

// HYPOTHESIS: a tree iterator's increment (_Inc); the nil flag is at +0x29 and the tree's value
// is not known.
struct fn_006e9ac0_node
{
	fn_006e9ac0_node* _Left;
	fn_006e9ac0_node* _Parent;
	fn_006e9ac0_node* _Right;
	char value[0x1d];
	char _Isnil;
};

class fn_006e9ac0_owner
{
public:
	void fn_006e9ac0();
	fn_006e9ac0_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006e9ac0
void fn_006e9ac0_owner::fn_006e9ac0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e9ac0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e9ac0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// FUNCTION: STARFLEETOP 0x006e9b10
void *fn_006e9b10_object::fn_006e9b10( unsigned int flags )
{
	fn_006e9290();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
