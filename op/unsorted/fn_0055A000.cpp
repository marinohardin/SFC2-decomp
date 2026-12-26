// Unit:      unsorted/fn_0055A000.cpp
// Functions: 0x0055a236 to 0x0055a821, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp (0x00428313)
#include "Common/Database/DatabaseID.h"
#include "unsorted/tStoresState__tFighterInfo.h"
#include "unsorted/tStoresState.h"
#include "unsorted/fn_00452b6f_elem.h"
#include <map>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_00486000_value.h"
#include "unsorted/fn_00485d7f_tree.h"

// The increment of the tree of unsorted/fn_00486000.cpp's map (0x00486096).
typedef std::map<nDatabase::tID, fn_00486000_value>::_Imp fn_0048605e_tree;
template<> void fn_0048605e_tree::iterator::_Inc();

// HYPOTHESIS: a tree iterator and its node (value up to +0x78, colour +0x78, is-nil +0x79); the
// owning tree is unknown.
struct fn_0055a821_Node
{
	fn_0055a821_Node* _Left;
	fn_0055a821_Node* _Parent;
	fn_0055a821_Node* _Right;
	char pad[0x78 - 0x0c];
	char _Color;
	char _Isnil;
	// HYPOTHESIS: the padding of an 8-byte-aligned value; the node is 0x80 bytes.
	char m7a[0x80 - 0x7a];
};

class fn_0055a821_Iterator
{
public:
	void fn_0055a821();

	fn_0055a821_Node* _Ptr;
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_0055C000.cpp's fn_0055c1a4_tree, for another
// instance, with its key at +0x10 of the node; fn_0055a6d4 is its _Insert(_X, _Y, _V).
struct fn_0055a62f_tree
{
	typedef fn_0055a821_Node node;
	class iterator : public fn_0055a821_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { _Ptr = _P; }
		iterator &operator--() { fn_0055a821(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	static const nDatabase::tID &_Key(node *_P) { return *reinterpret_cast<const nDatabase::tID *>(_P->pad + 4); }

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator fn_0055a6d4(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055a62f(const nDatabase::tID &_V);
	tStoresState::tItemRates &fn_0055a54c(const nDatabase::tID &_Kv);
	// HYPOTHESIS: the tree's clear.
	void fn_0055a5c9();
};

// fn_0055a5dd_Pair is in unsorted/fn_0055a5dd_Pair.h; empty lines keep the line numbers.
#include "unsorted/fn_0055a5dd_Pair.h"








// MATCH-ONLY: the library's vector assignment for this element, written out as the instance's
// explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x0055a39f
template<>
std::vector< fn_00452b6f_elem >& std::vector< fn_00452b6f_elem >::operator=( const std::vector< fn_00452b6f_elem >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_0055a39f_use( std::vector< fn_00452b6f_elem >& a, const std::vector< fn_00452b6f_elem >& b )
{
	a = b;
}

// HYPOTHESIS: writes a map by tID (its size, then each pair) to an output stream, though the
// symbol takes an input stream and a void pointer, as 0x0053e8db.
// FUNCTION: STARFLEETOP 0x0055a236
nDataStore::tInput& fn_0055a236( nDataStore::tInput& input, void* object )
{
	nDataStore::tOutput& output = *(nDataStore::tOutput*)&input;
	const std::map< nDatabase::tID, fn_00486000_value >& value = *(const std::map< nDatabase::tID, fn_00486000_value >*)object;

	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::map< nDatabase::tID, fn_00486000_value >::const_iterator i = value.begin();
		 i != value.end();
		 ((fn_0048605e_tree::iterator*)&i)->_Inc() )
	{
		output << (*i).first << (*i).second;
	}

	return input;
}

// HYPOTHESIS: reads a map of tItemRates by tID (its size, then each pair) into the stand-in tree.
// FUNCTION: STARFLEETOP 0x0055a297
nDataStore::tInput& fn_0055a297( nDataStore::tInput& input, void* object )
{
	fn_0055a62f_tree& value = *(fn_0055a62f_tree*)object;

	value.fn_0055a5c9();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		nDatabase::tID key;
		tStoresState::tItemRates data;
		input >> key >> data;
		value.fn_0055a54c( key ) = data;
	}

	return input;
}

// The compiler's assignment of tItemRates, which has no source line.
// FUNCTION: STARFLEETOP 0x0055a352 ??4tItemRates@tStoresState@@QAEAAV01@ABV01@@Z

// MATCH-ONLY: never called; makes VC6 emit the assignment above.
void fn_0055a352_use( tStoresState::tItemRates& a, const tStoresState::tItemRates& b )
{
	a = b;
}

// HYPOTHESIS: the tree's operator[].
// FUNCTION: STARFLEETOP 0x0055a54c
tStoresState::tItemRates &fn_0055a62f_tree::fn_0055a54c(const nDatabase::tID &_Kv)
{
	_Pairib _Ib = fn_0055a62f(fn_0055a5dd_Pair(_Kv, tStoresState::tItemRates()).first);
	return (*reinterpret_cast<tStoresState::tItemRates *>(reinterpret_cast<char *>(_Ib.first._Ptr) + 0x20));
}

// FUNCTION: STARFLEETOP 0x0055a5c9
void fn_0055a62f_tree::fn_0055a5c9()
{
	fn_00485d7f_tree* tree = (fn_00485d7f_tree*)this;
	tree->fn_00485d7f( tree->begin(), fn_00485d7f_tree::iterator( tree->m_head ) );
}

// FUNCTION: STARFLEETOP 0x0055a5dd
fn_0055a5dd_Pair::fn_0055a5dd_Pair(const nDatabase::tID& a, const tStoresState::tItemRates& b)
	: first(a), second(b)
{
}

// FUNCTION: STARFLEETOP 0x0055a62f
fn_0055a62f_tree::_Pairib fn_0055a62f_tree::fn_0055a62f(const nDatabase::tID &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V < _Key(_X);
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_0055a6d4(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_0055a6d4(_X, _Y, _V), true));
	else
		--_P;
	if (_Key(_P._Ptr) < _V)
		return (_Pairib(fn_0055a6d4(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: constructs a node value in place from another; declared as unsorted/fn_00559000.cpp
// defines it, though what this tree passes second is the value's address.
void fn_005590fc(nDatabase::tID* _P, int32u _V);

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x0055a6d4
fn_0055a62f_tree::iterator fn_0055a62f_tree::fn_0055a6d4(node *_X, node *_Y, const nDatabase::tID &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_005590fc(const_cast<nDatabase::tID *>(&_Key(_Z)), (int32u)&_V);
	++_Size;
	if (_Y == _Head || _X != _Nil || _V < _Key(_Y))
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

// HYPOTHESIS: the iterator's decrement.
// FUNCTION: STARFLEETOP 0x0055a821
void fn_0055a821_Iterator::fn_0055a821()
{
	if (_Ptr->_Color == 0 && _Ptr->_Parent->_Parent == _Ptr)
		_Ptr = _Ptr->_Right;
	else if (!_Ptr->_Left->_Isnil)
	{
		fn_0055a821_Node* p = _Ptr->_Left;
		while (!p->_Right->_Isnil)
			p = p->_Right;
		_Ptr = p;
	}
	else
	{
		fn_0055a821_Node* p;
		while (_Ptr == (p = _Ptr->_Parent)->_Left)
			_Ptr = p;
		_Ptr = p;
	}
}
