// Unit:      unsorted/fn_006D3000.cpp
// Functions: 0x006d31e0 to 0x006d3e00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006dbc40_Value.h"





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

#include "unsorted/fn_006d6200_Value.h"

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

#include "unsorted/fn_006d2e00_tree.h"

// HYPOTHESIS: the library's range erase of the tree 0x006d2e00 erases one element of, with the
// subtree erase (0x006d3ad0) inlined once.
// MATCH-ONLY: written as a member of a derived class, with that loop spelled out, because the
// original has a second copy (0x006dc5d0) and VC6 emits no unused inline member.
class fn_006d31e0_Tree : public fn_006d2e00_tree
{
public:
	iterator fn_006d31e0( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006d31e0
fn_006d31e0_Tree::iterator fn_006d31e0_Tree::fn_006d31e0( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006d3ad0_Tree *)this )->fn_006d3ad0( (fn_006d3ad0_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbc40_Value *)&_Value( _X ) )->fn_006dbc40();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// HYPOTHESIS: as 0x006d31e0, for the tree 0x006d34a0 erases one element of; the subtree erase is
// 0x006d3dc0 and the second copy 0x006dc510.
class fn_006d3880_Tree : public fn_006d34a0_tree
{
public:
	iterator fn_006d3880( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006d3880
fn_006d3880_Tree::iterator fn_006d3880_Tree::fn_006d3880( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006d3dc0_Tree *)this )->fn_006d3dc0( (fn_006d3dc0_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006d6200_Value *)&_Value( _X ) )->fn_006d6200();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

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
