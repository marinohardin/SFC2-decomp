// Unit:      unsorted/fn_0055C000.cpp
// Functions: 0x0055c1a4 to 0x0055c5eb, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"

#include "unsorted/fn_0055c1a4_tree.h"













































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

// fn_0055c249_tree is in unsorted/fn_0055c249_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0055c249_tree.h"






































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

// HYPOTHESIS: the library's _Construct for this tree's node value (unsorted/fn_0055B1D7.cpp).
struct fn_0055beb5_elem;
void fn_0055be5b( fn_0055beb5_elem* _P, const fn_0055beb5_elem& _V );

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x0055c2ee
fn_0055c1a4_tree::iterator fn_0055c1a4_tree::fn_0055c2ee(node *_X, node *_Y, const nDatabase::tID &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_0055be5b((fn_0055beb5_elem *)&_Z->_Value, (const fn_0055beb5_elem &)_V);
	++_Size;
	if (_Y == _Head || _X != _Nil || _V < _Y->_Value)
	{
		_Y->_Left = _Z;
		if (_Y == _Head)
		{
			_Head->_Parent = _Z;
			_Head->_Right = _Z;
		}
		else if (_Y == _Head->_Left)
			_Head->_Left = _Z;
	}
	else
	{
		_Y->_Right = _Z;
		if (_Y == _Head->_Right)
			_Head->_Right = _Z;
	}
	for (_X = _Z; _X != _Head->_Parent && _X->_Parent->_Color == 0; )
		if (_X->_Parent == _X->_Parent->_Parent->_Left)
		{
			_Y = _X->_Parent->_Parent->_Right;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Right)
				{
					_X = _X->_Parent;
					fn_00556fd0(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00558526(_X->_Parent->_Parent);
			}
		}
		else
		{
			_Y = _X->_Parent->_Parent->_Left;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Left)
				{
					_X = _X->_Parent;
					fn_00558526(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00556fd0(_X->_Parent->_Parent);
			}
		}
	_Head->_Parent->_Color = 1;
	return (iterator(_Z));
}

// HYPOTHESIS: the library's _Construct for this tree's node value (unsorted/fn_0055B1D7.cpp).
struct fn_0055bf23_elem;
void fn_0055be88( fn_0055bf23_elem* _P, const fn_0055bf23_elem& _V );

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x0055c438
fn_0055c249_tree::iterator fn_0055c249_tree::fn_0055c438(node *_X, node *_Y, const nDatabase::tID &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_0055be88((fn_0055bf23_elem *)&_Z->_Value, (const fn_0055bf23_elem &)_V);
	++_Size;
	if (_Y == _Head || _X != _Nil || _V < _Y->_Value)
	{
		_Y->_Left = _Z;
		if (_Y == _Head)
		{
			_Head->_Parent = _Z;
			_Head->_Right = _Z;
		}
		else if (_Y == _Head->_Left)
			_Head->_Left = _Z;
	}
	else
	{
		_Y->_Right = _Z;
		if (_Y == _Head->_Right)
			_Head->_Right = _Z;
	}
	for (_X = _Z; _X != _Head->_Parent && _X->_Parent->_Color == 0; )
		if (_X->_Parent == _X->_Parent->_Parent->_Left)
		{
			_Y = _X->_Parent->_Parent->_Right;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Right)
				{
					_X = _X->_Parent;
					fn_00556fd0(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00558526(_X->_Parent->_Parent);
			}
		}
		else
		{
			_Y = _X->_Parent->_Parent->_Left;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Left)
				{
					_X = _X->_Parent;
					fn_00558526(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00556fd0(_X->_Parent->_Parent);
			}
		}
	_Head->_Parent->_Color = 1;
	return (iterator(_Z));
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
