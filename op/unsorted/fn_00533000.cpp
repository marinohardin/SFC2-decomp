// Unit:      unsorted/fn_00533000.cpp
// Functions: 0x00533b23 to 0x00533efc, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_00533b23_elem.h"
#include "unsorted/fn_004793d2_owner.h"
#include "unsorted/fn_0042da9a_iterator.h"
#include "unsorted/fn_00534040_insert.h"
#include <map>
#include <string>
#include "Source/Scripting/ScriptMapData.h"

// HYPOTHESIS: the class is not known; only the string it compares, at +0x18, is declared.
class fn_00533b53_owner
{
public:
	int fn_00533b53(const std::string& aName);

	char		field_00[0x18];
	std::string	field_18;
};

// FUNCTION: STARFLEETOP 0x00533b23
fn_00533b23_elem::fn_00533b23_elem(const fn_00533b23_elem& other)
{
	field_0 = other.field_0;
	field_4 = other.field_4;
	field_8 = other.field_8;
}

// FUNCTION: STARFLEETOP 0x00533b3c
void fn_00533b23_elem::fn_00533b3c(fn_00533b23_elem other)
{
	field_0 = other.field_0;
	field_4 = other.field_4;
	field_8 = other.field_8;
}

// FUNCTION: STARFLEETOP 0x00533b53
int fn_00533b53_owner::fn_00533b53(const std::string& aName)
{
	return field_18 == aName;
}

// FUNCTION: STARFLEETOP 0x00533b6f
tMapObjectPoint tScriptMapData::mGetMapDimension() const
{
	return fMapDimension;
}

// Splits a one-character code into its group, returned, and its index within the group.
// FUNCTION: STARFLEETOP 0x00533b80
int fn_00533b80(char a1, int* a2)
{
	int type = 0;
	int index = -1;

	switch (a1)
	{
	case '&':
	case 'c':
		index++;
	case '?':
	case 'C':
		index++;
		type = 1;
		break;

	case ':':
	case 'b':
		index++;
	case ',':
	case 'B':
		index++;
		type = 2;
		break;

	case '$':
	case 'e':
		index++;
		type = 3;
		break;

	case '^':
	case 'f':
		index++;
		type = 4;
		break;

	case '~':
		index++;
		type = 5;
		break;

	case '%':
	case 'E':
		index++;
		type = 6;
		break;

	case '(':
		index++;
	case ')':
		index++;
	case '!':
		index++;
		type = 7;
		break;

	case '0': case '1': case '2': case '3': case '4':
	case '5': case '6': case '7': case '8': case '9':
		index = a1 - '0';
		type = 8;
		break;

	case '@':
		index = 10;
		type = 8;
		break;

	case '*':
		index++;
	case 'A':
	case ']':
		index++;
	case 'a':
	case '[':
		index++;
		type = 9;
		break;

	case '<':
	case 'd':
		index++;
	case '>':
	case 'D':
		index++;
		type = 10;
		break;

	case '#':
		index++;
		type = 11;
		break;

	case 'G': case 'H': case 'I': case 'J': case 'K': case 'L': case 'M':
	case 'N': case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T':
	case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
		index = a1 - 'G';
		type = 17;
		break;

	case 'g': case 'h': case 'i': case 'j': case 'k': case 'l': case 'm':
	case 'n': case 'o': case 'p': case 'q': case 'r': case 's': case 't':
	case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
		index = a1 - 'G';
		type = 18;
		break;

	case '{':
		index++;
		type = 21;
		break;
	}

	*a2 = index;
	return type;
}

// HYPOTHESIS: a map from a character to a word; only the key's size and the zero the value starts
// with are known.
// MATCH-ONLY: written as a specialization so the library's body sits in this unit.
typedef std::map<char, int> fn_00533ce4_map;
typedef std::_Tree<char, std::pair<const char, int>, std::map<char, int>::_Kfn, std::less<char>, std::allocator<int> > fn_00533dc6_tree;
template<> fn_00533dc6_tree::_Pairib fn_00533dc6_tree::insert( const value_type& _V );	// 0x00533dc6
template<> fn_00533dc6_tree::iterator fn_00533dc6_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V );	// 0x00533efc

// FUNCTION: STARFLEETOP 0x00533ce4
template<> int& fn_00533ce4_map::operator[](const char& _Kv)
{
	iterator _P = insert(value_type(_Kv, int())).first;
	return ((*_P).second);
}

// MATCH-ONLY: never read; the address taken makes VC6 emit the inline member above out of line.
int& (fn_00533ce4_map::*g_fn_00533ce4)(const char&) = &fn_00533ce4_map::operator[];

// HYPOTHESIS: a map from a character to a string; the value starts as an empty string and sits
// at +0x4 of the pair.
// MATCH-ONLY: written as a specialization so the library's body sits in this unit.
typedef std::map<char, std::string> fn_00533d0d_map;

// FUNCTION: STARFLEETOP 0x00533d0d
template<> std::string& fn_00533d0d_map::operator[](const char& _Kv)
{
	iterator _P = insert(value_type(_Kv, std::string())).first;
	return ((*_P).second);
}

// MATCH-ONLY: never read; the address taken makes VC6 emit the inline member above out of line.
std::string& (fn_00533d0d_map::*g_fn_00533d0d)(const char&) = &fn_00533d0d_map::operator[];

// HYPOTHESIS: the tree of 0x0055dd78, from the _Init it calls (0x0055fd14).
typedef fn_0055dd78_tree fn_00533da0_tree;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00533da0
template<> fn_00533da0_tree::_Tree( const fn_0055dd78_less& _Parg, bool _Marg, const std::allocator<int>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line, and only that one of
// the tree's members.
#pragma inline_depth(0)
fn_00533da0_tree* fn_00533da0_use()
{
	return new fn_00533da0_tree( fn_0055dd78_less(), false, std::allocator<int>() );
}
#pragma inline_depth()

// The game's out-of-line copy of the library's tree insert, for the tree of 0x00533ce4's map.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the iterator's
// decrement is called by the name its address has.
// FUNCTION: STARFLEETOP 0x00533dc6
template<> fn_00533dc6_tree::_Pairib fn_00533dc6_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	// MATCH-ONLY: the nil node and _Multi are read from the object (+0x8, +0xc), where the original's library kept them.
	while ( _X != *(_Nodeptr*)( (char*)this + 8 ) )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( *( (char*)this + 0xc ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		((fn_004793d2_owner*)&_P)->fn_004793d2();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// The same insert, for the tree of 0x00533d0d's map.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the iterator's
// decrement is called by the name its address has.
// FUNCTION: STARFLEETOP 0x00533e61
template<> fn_00533e61_tree::_Pairib fn_00533e61_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	// MATCH-ONLY: the nil node and _Multi are read from the object (+0x8, +0xc), where the original's library kept them.
	while ( _X != *(_Nodeptr*)( (char*)this + 8 ) )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( *( (char*)this + 0xc ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		((fn_0042da9a_iterator*)&_P)->fn_0042dcfb();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

void fn_005bd317(void* dest, const void* src);

// The game's out-of-line copy of the library's tree _Insert, for the tree of 0x00533dc6.
// HYPOTHESIS: 0x005bd317 is the value's _Construct, 0x00556fd0 and 0x00558526 the rotations.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00533efc
template<> fn_00533dc6_tree::iterator fn_00533dc6_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
{
	// MATCH-ONLY: the original's library built the node itself: colour byte at +0x14, nil flag at
	// +0x15, a per-instance nil node at +0x8 and the size at +0x10.
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	*( (char*)_Z + 0x14 ) = 0;
	*( (char*)_Z + 0x15 ) = 0;
	_Parent( _Z ) = _Y;
	_Left( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Right( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	fn_005bd317( &_Value( _Z ), &_V );
	++*(size_type*)( (char*)this + 0x10 );
	if ( _Y == _Head || _X != *(_Nodeptr*)( (char*)this + 8 ) || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && *( (char*)_Parent( _X ) + 0x14 ) == 0; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x14 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Y + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x14 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Y + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	*( (char*)_Root() + 0x14 ) = 1;
	return ( iterator( _Z ) );
}
