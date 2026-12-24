// Unit:      unsorted/fn_006DD000.cpp
// Functions: 0x006dd3b0 to 0x006ddee0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>

#include "unsorted/tElement_006d56b0.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbc40_Value.h"

// HYPOTHESIS: the value the call at 0x006dbcb0 destroys; its class is not known.
struct fn_006dbcb0_Value
{
    void fn_006dbcb0();
};

// HYPOTHESIS: the value the call at 0x006dbd80 destroys; its class is not known.
struct fn_006dbd80_Value
{
    void fn_006dbd80();
};

// HYPOTHESIS: a std::map tree's _Erase(node) whose value needs no destruction. Its class is not
// known.
struct fn_006dd3e0_Node
{
	fn_006dd3e0_Node* left;
	fn_006dd3e0_Node* parent;
	fn_006dd3e0_Node* right;
};

class fn_006dd3e0_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd3e0_Node* field_8;
	void fn_006dd3e0(fn_006dd3e0_Node* node);
	fn_006dd3e0_Node* Nil() { return field_8; }
};

// FUNCTION: STARFLEETOP 0x006dd3e0
void fn_006dd3e0_Tree::fn_006dd3e0(fn_006dd3e0_Node* node)
{
	for (fn_006dd3e0_Node* y = node; y != Nil(); node = y) {
		fn_006dd3e0(y->right);
		y = y->left;
		operator delete(node);
	}
}

// HYPOTHESIS: a std::map tree's _Erase(node): the links are at +0 and +8, the value at +0xc and the
// nil node at +8 of the tree. Its class is not known.
struct fn_006dd800_Node
{
	fn_006dd800_Node* left;
	fn_006dd800_Node* parent;
	fn_006dd800_Node* right;
	char value[4];
};

class fn_006dd800_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd800_Node* field_8;
	void fn_006dd800(fn_006dd800_Node* node);
};

// FUNCTION: STARFLEETOP 0x006dd800
void fn_006dd800_Tree::fn_006dd800(fn_006dd800_Node* node)
{
	for (fn_006dd800_Node* y = node; y != field_8; node = y) {
		fn_006dd800(y->right);
		y = y->left;
		((fn_006dbcb0_Value*)node->value)->fn_006dbcb0();
		operator delete(node);
	}
}

// HYPOTHESIS: a std::map tree's _Erase(node), as 0x006dd800.
struct fn_006dd840_Node
{
	fn_006dd840_Node* left;
	fn_006dd840_Node* parent;
	fn_006dd840_Node* right;
	char value[4];
};

class fn_006dd840_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd840_Node* field_8;
	void fn_006dd840(fn_006dd840_Node* node);
};

// FUNCTION: STARFLEETOP 0x006dd840
void fn_006dd840_Tree::fn_006dd840(fn_006dd840_Node* node)
{
	for (fn_006dd840_Node* y = node; y != field_8; node = y) {
		fn_006dd840(y->right);
		y = y->left;
		((fn_006d6200_Value*)node->value)->fn_006d6200();
		operator delete(node);
	}
}

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does.
class tObject_006dd8c0
{
public:
	std::list<tElement_006d56b0>::iterator fn_006dd8c0( std::list<tElement_006d56b0>::iterator where );

	std::list<tElement_006d56b0> mList;
};

// FUNCTION: STARFLEETOP 0x006dd8c0
std::list<tElement_006d56b0>::iterator tObject_006dd8c0::fn_006dd8c0( std::list<tElement_006d56b0>::iterator where )
{
	mList.erase( where++ );
	return where;
}

// HYPOTHESIS: a std::map tree's _Erase(node), as 0x006dd800.
struct fn_006dd900_Node
{
	fn_006dd900_Node* left;
	fn_006dd900_Node* parent;
	fn_006dd900_Node* right;
	char value[4];
};

class fn_006dd900_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd900_Node* field_8;
	void fn_006dd900(fn_006dd900_Node* node);
};

// FUNCTION: STARFLEETOP 0x006dd900
void fn_006dd900_Tree::fn_006dd900(fn_006dd900_Node* node)
{
	for (fn_006dd900_Node* y = node; y != field_8; node = y) {
		fn_006dd900(y->right);
		y = y->left;
		((fn_006dbc40_Value*)node->value)->fn_006dbc40();
		operator delete(node);
	}
}

// HYPOTHESIS: a std::map tree's _Erase(node), as 0x006dd800.
struct fn_006dd940_Node
{
	fn_006dd940_Node* left;
	fn_006dd940_Node* parent;
	fn_006dd940_Node* right;
	char value[4];
};

class fn_006dd940_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd940_Node* field_8;
	void fn_006dd940(fn_006dd940_Node* node);
};

// FUNCTION: STARFLEETOP 0x006dd940
void fn_006dd940_Tree::fn_006dd940(fn_006dd940_Node* node)
{
	for (fn_006dd940_Node* y = node; y != field_8; node = y) {
		fn_006dd940(y->right);
		y = y->left;
		((fn_006dbd80_Value*)node->value)->fn_006dbd80();
		operator delete(node);
	}
}

// HYPOTHESIS: the iterator of a std::map tree and its decrement (_Dec): the links are at +0, +4 and
// +8, the value at +0xc, the colour (red 0) and the nil flag after it. Its class is not known.
struct fn_006dde80_Node
{
	fn_006dde80_Node* left;
	fn_006dde80_Node* parent;
	fn_006dde80_Node* right;
	char value[0x24];
	char color;
	char isnil;
};

class fn_006dde80_Iterator
{
public:
	fn_006dde80_Node* node;
	void fn_006dde80();
};

// FUNCTION: STARFLEETOP 0x006dde80
void fn_006dde80_Iterator::fn_006dde80()
{
	if (node->color == 0 && node->parent->parent == node)
		node = node->right;
	else if (!node->left->isnil) {
		fn_006dde80_Node* y = node->left;
		while (!y->right->isnil)
			y = y->right;
		node = y;
	}
	else {
		fn_006dde80_Node* y;
		while (node == (y = node->parent)->left)
			node = y;
		node = y;
	}
}
