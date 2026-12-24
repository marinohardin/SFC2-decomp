// Unit:      unsorted/fn_0055973A.cpp
// Functions: 0x0055973a to 0x00559987, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_0042c4e6_Tree.h"

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005580F9.cpp's fn_0055873f_tree, for another
// instance whose node holds its tID at +0x10; fn_00559987 is its _Insert(_X, _Y, _V), and
// 0x0042c69f its iterator's decrement. The owning class is unknown.
struct fn_005598e2_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		char m0c[4];
		nDatabase::tID _Value;
	};
	class iterator : public fn_0042c69f_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { m00_node = (fn_0042c053_Node *)_P; }
		iterator &operator--() { fn_0042c69f(); return (*this); }
		bool operator==(const iterator &_X) const { return (m00_node == _X.m00_node); }
		node *_Node() const { return ((node *)m00_node); }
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
	iterator end() { return (iterator(_Head)); }
	// HYPOTHESIS: the find (0x0055973a) and _Lbound (0x0056eeb2) of a tree with the same key offset.
	iterator fn_0055973a(const nDatabase::tID &_Kv);
	node *fn_0056eeb2(const nDatabase::tID &_Kv) const;
	iterator fn_00559987(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_005598e2(const nDatabase::tID &_V);
};

// FUNCTION: STARFLEETOP 0x0055973a
fn_005598e2_tree::iterator fn_005598e2_tree::fn_0055973a(const nDatabase::tID &_Kv)
{
	iterator _P = iterator(fn_0056eeb2(_Kv));
	return (_P == end() || _Kv < _P._Node()->_Value ? end() : _P);
}

// FUNCTION: STARFLEETOP 0x005598e2
fn_005598e2_tree::_Pairib fn_005598e2_tree::fn_005598e2(const nDatabase::tID &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V < _X->_Value;
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_00559987(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_00559987(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Node()->_Value < _V)
		return (_Pairib(fn_00559987(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}
