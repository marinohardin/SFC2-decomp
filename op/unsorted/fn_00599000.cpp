// Unit:      unsorted/fn_00599000.cpp
// Functions: 0x0059918c to 0x00599fee, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>

#include "unsorted/fn_00599c87_tree.h"
// The tree is in unsorted/fn_00599c87_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0059a137_Iterator.h"
























































#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_004d2143_tree.h"
#include "unsorted/tObject_004cf9b3.h"

// FUNCTION: STARFLEETOP 0x0059918c
fn_0059918c_entry::fn_0059918c_entry() :
	m04(),
	m44()
{
}

// FUNCTION: STARFLEETOP 0x005991db ??1fn_0059918c_entry@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00599224
fn_0059918c_entry& fn_0059918c_entry::fn_00599224( const fn_0059918c_entry& other )
{
	m00 = other.m00;
	m04 = other.m04;
	((fn_00715500_Object*)&m14)->fn_00715500( (int32u)&other.m14 );
	m44 = other.m44;
	m54 = other.m54;
	return *this;
}

// FUNCTION: STARFLEETOP 0x00599aa1 ??1fn_00599aa1_entry@@QAE@XZ

// The library's find on that tree; tSFCPlayer reaches the same code through a set.
// HYPOTHESIS: the original most likely returns the iterator by value: it reads the node before the
// result pointer, this form reads them the other way round. The callers' signature is kept.
// FUNCTION: STARFLEETOP 0x00599af1
void tObject_004cf9b3::fn_00599af1( tListIterator_004cf9b3 *result, char *const &key )
{
	tListIterator_004cf9b3 p;
	p.fpNode = (tListNode_004cf9b3*)((fn_004d2143_tree*)this)->fn_004d2143( *(const unsigned long*)&key );
	*result = (p.fpNode == end().fpNode || key < p.fpNode->fpValue) ? end() : p;
}

// HYPOTHESIS: the iterator's increment, the library's _Inc.
// FUNCTION: STARFLEETOP 0x00599b2b
void fn_00599c87_tree::iterator::fn_00599b2b()
{
	if (!_Ptr->_Right->_Isnil)
		_Ptr = _Min(_Ptr->_Right);
	else
	{
		node *_P;
		while (_Ptr == (_P = _Ptr->_Parent)->_Right)
			_Ptr = _P;
		if (_Ptr->_Right != _P)
			_Ptr = _P;
	}
}

// HYPOTHESIS: the library's tree insert, as 0x005ca812; the key is compared unsigned.
// FUNCTION: STARFLEETOP 0x00599bec
std::pair<fn_00599c87_tree::iterator, bool> fn_00599c87_tree::fn_00599bec(const unsigned long &_V)
{
	node *x = _Head->_Parent;
	node *y = _Head;
	bool less = true;
	while (x != _Nil)
	{
		y = x;
		less = _V < *(const unsigned long *)&x->_Value;
		x = less ? x->_Left : x->_Right;
	}
	if (m0c[0])
		return (std::pair<iterator, bool>(iterator(fn_00599fee(x, y, _V)._Ptr), true));
	iterator p = iterator(y);
	if (!less)
		;
	else if (p._Ptr == _Head->_Left)
		return (std::pair<iterator, bool>(iterator(fn_00599fee(x, y, _V)._Ptr), true));
	else
		((fn_0059a137_Iterator *)&p)->fn_0059a137();
	if (*(const unsigned long *)&p._Ptr->_Value < _V)
		return (std::pair<iterator, bool>(iterator(fn_00599fee(x, y, _V)._Ptr), true));
	return (std::pair<iterator, bool>(iterator(p._Ptr), false));
}

// FUNCTION: STARFLEETOP 0x00599c87
fn_00599c87_tree::iterator fn_00599c87_tree::fn_00599c87(iterator _F, iterator _L)
{
	if (size() == 0 || _F != begin() || _L != end())
		{while (_F != _L)
			fn_00599d4b(_F++);
		return (_F); }
	else
		{fn_00599fb6(_Head->_Parent);
		_Head->_Parent = _Nil, _Size = 0;
		_Head->_Left = _Head, _Head->_Right = _Head;
		return (begin()); }
}

// FUNCTION: STARFLEETOP 0x00599cfb
void fn_00599c87_tree::fn_00599cfb()
{
	_Nil = _Buynode(0, 1);
	_Nil->_Isnil = 1;
	_Nil->_Left = 0, _Nil->_Right = 0;
	_Head = _Buynode(_Nil, 0);
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// FUNCTION: STARFLEETOP 0x00599d4b
fn_00599c87_tree::iterator fn_00599c87_tree::fn_00599d4b(iterator _P)
{
	node *_X;
	node *_Y = (_P++)._Ptr;
	node *_Z = _Y;
	if (_Y->_Left == _Nil)
		_X = _Y->_Right;
	else if (_Y->_Right == _Nil)
		_X = _Y->_Left;
	else
		_Y = _Min(_Y->_Right), _X = _Y->_Right;
	if (_Y != _Z)
		{_Z->_Left->_Parent = _Y;
		_Y->_Left = _Z->_Left;
		if (_Y == _Z->_Right)
			_X->_Parent = _Y;
		else
			{_X->_Parent = _Y->_Parent;
			_Y->_Parent->_Left = _X;
			_Y->_Right = _Z->_Right;
			_Z->_Right->_Parent = _Y; }
		if (_Root() == _Z)
			_Root() = _Y;
		else if (_Z->_Parent->_Left == _Z)
			_Z->_Parent->_Left = _Y;
		else
			_Z->_Parent->_Right = _Y;
		_Y->_Parent = _Z->_Parent;
		std::swap(_Y->_Color, _Z->_Color);
		_Y = _Z; }
	else
		{_X->_Parent = _Y->_Parent;
		if (_Root() == _Z)
			_Root() = _X;
		else if (_Z->_Parent->_Left == _Z)
			_Z->_Parent->_Left = _X;
		else
			_Z->_Parent->_Right = _X;
		if (_Lmost() != _Z)
			;
		else if (_Z->_Right == _Nil)
			_Lmost() = _Z->_Parent;
		else
			_Lmost() = _Min(_X);
		if (_Rmost() != _Z)
			;
		else if (_Z->_Left == _Nil)
			_Rmost() = _Z->_Parent;
		else
			_Rmost() = _Max(_X); }
	if (_Y->_Color == 1)
		{while (_X != _Root() && _X->_Color == 1)
			if (_X == _X->_Parent->_Left)
				{node *_W = _X->_Parent->_Right;
				if (_W->_Color == 0)
					{_W->_Color = 1;
					_X->_Parent->_Color = 0;
					fn_00556fd0(_X->_Parent);
					_W = _X->_Parent->_Right; }
				if (_W->_Left->_Color == 1
					&& _W->_Right->_Color == 1)
					{_W->_Color = 0;
					_X = _X->_Parent; }
				else
					{if (_W->_Right->_Color == 1)
						{_W->_Left->_Color = 1;
						_W->_Color = 0;
						fn_00558526(_W);
						_W = _X->_Parent->_Right; }
					_W->_Color = _X->_Parent->_Color;
					_X->_Parent->_Color = 1;
					_W->_Right->_Color = 1;
					fn_00556fd0(_X->_Parent);
					break; }}
			else
				{node *_W = _X->_Parent->_Left;
				if (_W->_Color == 0)
					{_W->_Color = 1;
					_X->_Parent->_Color = 0;
					fn_00558526(_X->_Parent);
					_W = _X->_Parent->_Left; }
				if (_W->_Right->_Color == 1
					&& _W->_Left->_Color == 1)
					{_W->_Color = 0;
					_X = _X->_Parent; }
				else
					{if (_W->_Left->_Color == 1)
						{_W->_Right->_Color = 1;
						_W->_Color = 0;
						fn_00556fd0(_W);
						_W = _X->_Parent->_Left; }
					_W->_Color = _X->_Parent->_Color;
					_X->_Parent->_Color = 1;
					_W->_Left->_Color = 1;
					fn_00558526(_X->_Parent);
					break; }}
		_X->_Color = 1; }
	(&_Y->_Value)->~fn_00599aa1_entry();
	operator delete(_Y);
	--_Size;
	return (_P);
}

// HYPOTHESIS: the library's subtree erase of that tree.
// FUNCTION: STARFLEETOP 0x00599fb6
void fn_00599c87_tree::fn_00599fb6(node *_X)
{
	for (node *_Y = _X; _Y != _Nil; _X = _Y)
	{
		fn_00599fb6(_Y->_Right);
		_Y = _Y->_Left;
		(&_X->_Value)->~fn_00599aa1_entry();
		operator delete(_X);
	}
}
