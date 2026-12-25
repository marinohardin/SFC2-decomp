#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_00557000.cpp
// Functions: 0x00557011 to 0x0055763a, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005572ff_Pair.h"
#include <new>

#include "unsorted/fn_00557011_Iterator.h"
#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"



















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

// HYPOTHESIS: the stream output of the map from tID to tAuctionItem: the count, then each pair.
// FUNCTION: STARFLEETOP 0x00557049
nDataStore::tOutput& fn_00557049( nDataStore::tOutput& output, const fn_00556ab0_Member& value )
{
	int32u count = value.field_10;
	output.Write( (const byte*)&count, sizeof( count ) );
	fn_00557011_Node* head = (fn_00557011_Node*)value.field_04;
	fn_00557011_Iterator i;
	for( i.ptr = head->left; i.ptr != (fn_00557011_Node*)value.field_04; i.fn_00557011() )
	{
		const tAuctionItem* second = &( (const fn_005572ff_Pair*)( (char*)i.ptr + 0x10 ) )->second;
		output << ( (const fn_005572ff_Pair*)( (char*)i.ptr + 0x10 ) )->first << *second;
	}
	return output;
}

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
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0xc8 - 0x10 - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
		char _Tail[0xd0 - 0xca];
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
	// The left and the right rotation.
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator fn_005574c2(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055741d(const nDatabase::tID &_V);
};

// HYPOTHESIS: the owner of that tree, a map from tID to tAuctionItem.
class fn_00557334_map
{
public:
	tAuctionItem& fn_00557334(const nDatabase::tID& key);
	// HYPOTHESIS: the map's clear(), from its one known caller, 0x005570b5.
	void fn_005573b7();

	fn_0055741d_tree m_0x00;
};

// HYPOTHESIS: the stream input of that map: the count, then each key and item.
// FUNCTION: STARFLEETOP 0x005570b5
nDataStore::tInput& fn_005570b5( nDataStore::tInput& input, fn_00556ab0_Member& value )
{
	( (fn_00557334_map*)&value )->fn_005573b7();

	int32u count = 0;
	input.Read( (byte*)&count, sizeof( count ) );

	for( int32u i = 0; i < count; i++ )
	{
		nDatabase::tID first;
		tAuctionItem second;
		input >> first >> second;
		( (fn_00557334_map*)&value )->fn_00557334( first ) = second;
	}

	return input;
}

// HYPOTHESIS: the library allocator's construct() instantiation for fn_005572ff_Pair. Its callers
// declare it with the key's type and pass the address of the pair to copy as the integer.
// FUNCTION: STARFLEETOP 0x00557180
void fn_00557180(nDatabase::tID* _P, int32u _V)
{
	new ((void*)_P) fn_005572ff_Pair(*(const fn_005572ff_Pair*)_V);
}

// HYPOTHESIS: the implicit memberwise copy constructor of the tree's value, written out.
// FUNCTION: STARFLEETOP 0x005571ad
fn_005572ff_Pair::fn_005572ff_Pair(const fn_005572ff_Pair& other)
	: first(other.first), second(other.second)
{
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

// HYPOTHESIS: the map's operator[], as 0x0055c039.
// FUNCTION: STARFLEETOP 0x00557334
tAuctionItem& fn_00557334_map::fn_00557334(const nDatabase::tID& key)
{
	fn_0055741d_tree::_Pairib r = m_0x00.fn_0055741d(fn_005572ff_Pair(key, tAuctionItem()).first);
	return ((fn_005572ff_Pair*)&r.first._Node()->_Value)->second;
}

// FUNCTION: STARFLEETOP 0x005573cb
fn_005572ff_Pair::fn_005572ff_Pair(const nDatabase::tID& a, const tAuctionItem& b)
	: first(a), second(b)
{
}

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

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x005574c2
fn_0055741d_tree::iterator fn_0055741d_tree::fn_005574c2(node *_X, node *_Y, const nDatabase::tID &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_00557180(&_Z->_Value, (int32u)&_V);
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
