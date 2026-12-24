// Unit:      unsorted/fn_00557000.cpp
// Functions: 0x00557011 to 0x0055763a, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005572ff_Pair.h"
#include <new>

// HYPOTHESIS: a tree iterator's increment (_Inc), of the tree of unsorted/fn_00556ae8_tree.h; the
// nil flag of its node sits at +0xc9. The body returns nothing, unlike that header's declaration,
// so it is written on a class of its own.
struct fn_00557011_Node
{
	fn_00557011_Node* left;
	fn_00557011_Node* parent;
	fn_00557011_Node* right;
	char pad0c[0xc9 - 0x0c];
	char isnil;
};

class fn_00557011_Iterator
{
public:
	void fn_00557011();

	fn_00557011_Node* ptr;
};

// FUNCTION: STARFLEETOP 0x00557011
void fn_00557011_Iterator::fn_00557011()
{
	if (!ptr->right->isnil) {
		fn_00557011_Node* r = ptr->right;
		while (!r->left->isnil)
			r = r->left;
		ptr = r;
	} else {
		fn_00557011_Node* node;
		while (ptr == (node = ptr->parent)->right)
			ptr = node;
		if (ptr->right != node)
			ptr = node;
	}
}

// HYPOTHESIS: the library allocator's construct() instantiation for nDatabase::tID.
// HYPOTHESIS: the original calls 0x005571ad, a constructor the table names tID but which is not
// the one at 0x006fa410 that this calls; which constructor it is has not been recovered.
// FUNCTION: STARFLEETOP 0x00557180
void fn_00557180(nDatabase::tID* _P, int32u _V)
{
	new ((void*)_P) nDatabase::tID(_V);
}

// MATCH-ONLY: never called; it makes VC6 emit tAuctionItem's implicit copy constructor
// (0x00557200). Turning inlining off here would also turn it off inside that constructor.
void fn_00557200_use( tAuctionItem* p, const tAuctionItem& item )
{
	new ((void*)p) tAuctionItem( item );
}

// The copy constructor is implicit.
// FUNCTION: STARFLEETOP 0x00557200 ??0tAuctionItem@@QAE@ABV0@@Z

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
#pragma inline_depth(0)
void fn_005572ff_use( fn_005572ff_Pair* pair )
{
	pair->fn_005572ff_Pair::~fn_005572ff_Pair();
}
#pragma inline_depth()

// The destructor is implicit.
// FUNCTION: STARFLEETOP 0x005572ff ??1fn_005572ff_Pair@@QAE@XZ

// HYPOTHESIS: the tree insert(_V) of fn_0055873f_tree (unsorted/fn_005580F9.cpp), for another
// instance: here the key sits at +0x10 of the node, after four bytes of unknown use.
// fn_0055763a is the iterator's decrement and fn_005574c2 the _Insert(_X, _Y, _V).
// HYPOTHESIS: the node of that tree: the colour and the nil flag sit at +0xc8 and +0xc9.
struct fn_0055763a_Node
{
	fn_0055763a_Node* left;
	fn_0055763a_Node* parent;
	fn_0055763a_Node* right;
	char pad0c[0xc8 - 0x0c];
	char color;
	char isnil;
};

class fn_0055763a_Iterator
{
public:
	void fn_0055763a();

	fn_0055763a_Node* ptr;
};

struct fn_0055741d_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		char _Pad[4];
		nDatabase::tID _Value;
	};
	class iterator : public fn_0055763a_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { ptr = (fn_0055763a_Node*)_P; }
		iterator &operator--() { fn_0055763a(); return (*this); }
		bool operator==(const iterator &_X) const { return (ptr == _X.ptr); }
		node *_Node() const { return ((node *)ptr); }
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator fn_005574c2(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055741d(const nDatabase::tID &_V);
};

// FUNCTION: STARFLEETOP 0x0055741d
fn_0055741d_tree::_Pairib fn_0055741d_tree::fn_0055741d(const nDatabase::tID &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V < _X->_Value;
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_005574c2(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_005574c2(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Node()->_Value < _V)
		return (_Pairib(fn_005574c2(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x0055763a
void fn_0055763a_Iterator::fn_0055763a()
{
	if (ptr->color == 0 && ptr->parent->parent == ptr)
		ptr = ptr->right;
	else if (!ptr->left->isnil)
	{
		fn_0055763a_Node* p = ptr->left;
		while (!p->right->isnil)
			p = p->right;
		ptr = p;
	}
	else
	{
		fn_0055763a_Node* p;
		while (ptr == (p = ptr->parent)->left)
			ptr = p;
		ptr = p;
	}
}
