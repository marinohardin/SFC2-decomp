// Unit:      unsorted/fn_0055C000.cpp
// Functions: 0x0055c1a4 to 0x0055c5eb, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_0055c2ee is its _Insert(_X, _Y, _V).
struct fn_0055c1a4_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0x2c - 0x0c - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void fn_0055c5b0();
		iterator &operator--() { fn_0055c5b0(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		node *_Ptr;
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
	iterator fn_0055c2ee(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055c1a4(const nDatabase::tID &_V);
};

// FUNCTION: STARFLEETOP 0x0055c1a4
fn_0055c1a4_tree::_Pairib fn_0055c1a4_tree::fn_0055c1a4(const nDatabase::tID &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V < _X->_Value;
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_0055c2ee(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_0055c2ee(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Ptr->_Value < _V)
		return (_Pairib(fn_0055c2ee(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_0055c438 is its _Insert(_X, _Y, _V).
struct fn_0055c249_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0x228 - 0x0c - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void fn_0055c5eb();
		iterator &operator--() { fn_0055c5eb(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		node *_Ptr;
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
	iterator fn_0055c438(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055c249(const nDatabase::tID &_V);
};

// FUNCTION: STARFLEETOP 0x0055c249
fn_0055c249_tree::_Pairib fn_0055c249_tree::fn_0055c249(const nDatabase::tID &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V < _X->_Value;
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_0055c438(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_0055c438(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Ptr->_Value < _V)
		return (_Pairib(fn_0055c438(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x0055c5b0
void fn_0055c1a4_tree::iterator::fn_0055c5b0()
{
	if (_Ptr->_Color == 0 && _Ptr->_Parent->_Parent == _Ptr)
		_Ptr = _Ptr->_Right;
	else if (!_Ptr->_Left->_Isnil)
	{
		fn_0055c1a4_tree::node* p = _Ptr->_Left;
		while (!p->_Right->_Isnil)
			p = p->_Right;
		_Ptr = p;
	}
	else
	{
		fn_0055c1a4_tree::node* p;
		while (_Ptr == (p = _Ptr->_Parent)->_Left)
			_Ptr = p;
		_Ptr = p;
	}
}

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x0055c5eb
void fn_0055c249_tree::iterator::fn_0055c5eb()
{
	if (_Ptr->_Color == 0 && _Ptr->_Parent->_Parent == _Ptr)
		_Ptr = _Ptr->_Right;
	else if (!_Ptr->_Left->_Isnil)
	{
		fn_0055c249_tree::node* p = _Ptr->_Left;
		while (!p->_Right->_Isnil)
			p = p->_Right;
		_Ptr = p;
	}
	else
	{
		fn_0055c249_tree::node* p;
		while (_Ptr == (p = _Ptr->_Parent)->_Left)
			_Ptr = p;
		_Ptr = p;
	}
}
