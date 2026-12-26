// Unit:      unsorted/fn_0055973A.cpp
// Functions: 0x0055973a to 0x00559987, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp (0x00428313)
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_0042c4e6_Tree.h"
#include <map>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_004859f4_tree.h"

// The clear of the map's tree (0x005598ce), which the original calls out of line.
typedef std::map< nDatabase::tID, double >::_Imp fn_005598ce_tree;
template<> void fn_005598ce_tree::clear();

// The tree is in unsorted/fn_005598e2_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_005598e2_tree.h"



















































// FUNCTION: STARFLEETOP 0x0055973a
fn_005598e2_tree::iterator fn_005598e2_tree::fn_0055973a(const nDatabase::tID &_Kv)
{
	iterator _P = iterator(fn_0056eeb2(_Kv));
	return (_P == end() || _Kv < _P._Node()->_Value ? end() : _P);
}

// HYPOTHESIS: writes a map of doubles by tID (its size, then each pair) to an output stream,
// though the symbol takes an input stream and a void pointer, as 0x0053e8db.
// FUNCTION: STARFLEETOP 0x0055977b
nDataStore::tInput& fn_0055977b( nDataStore::tInput& input, void* object )
{
	nDataStore::tOutput& output = *(nDataStore::tOutput*)&input;
	const std::map< nDatabase::tID, double >& value = *(const std::map< nDatabase::tID, double >*)object;

	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::map< nDatabase::tID, double >::const_iterator i = value.begin();
		 i != value.end();
		 ((fn_00485d0b_tree::iterator*)&i)->_Inc() )
	{
		output << (*i).first << (*i).second;
	}

	return input;
}

// HYPOTHESIS: reads that map back; the tree's operator[] (0x0055986f) is on the stand-in tree.
// FUNCTION: STARFLEETOP 0x005597df
nDataStore::tInput& fn_005597df( nDataStore::tInput& input, void* object )
{
	std::map< nDatabase::tID, double >& value = *(std::map< nDatabase::tID, double >*)object;

	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		nDatabase::tID key;
		double data;
		input >> key >> data;
		((fn_005598e2_tree*)&value)->fn_0055986f( key ) = data;
	}

	return input;
}

// HYPOTHESIS: the tree's operator[].
// FUNCTION: STARFLEETOP 0x0055986f
double &fn_005598e2_tree::fn_0055986f(const nDatabase::tID &_Kv)
{
	_Pairib _Ib = fn_005598e2(std::pair<const nDatabase::tID, double>(_Kv, double()).first);
	return (*reinterpret_cast<double *>(_Ib.first._Node()->_Rest));
}

// The clear of the map's tree, over the range erase of fn_004859f4_tree.
// FUNCTION: STARFLEETOP 0x005598ce
template<> void fn_005598ce_tree::clear()
{
	fn_004859f4_tree* tree = (fn_004859f4_tree*)this;
	tree->fn_004859f4( tree->begin(), fn_004859f4_tree::iterator( tree->m_head ) );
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

// HYPOTHESIS: constructs a node value in place from another; the symbol table's name for 0x005590cb
// is a constructor of nDatabase::tID, which does not fit this two-argument call.
void fn_005590cb(void* dest, const void* src);

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x00559987
fn_005598e2_tree::iterator fn_005598e2_tree::fn_00559987(node *_X, node *_Y, const nDatabase::tID &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_005590cb(&_Z->_Value, &_V);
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
