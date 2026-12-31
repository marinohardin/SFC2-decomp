// Unit:      unsorted/fn_00706000.cpp
// Functions: 0x00706010 to 0x00706fe0, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <set>
#include <utility>
#include <vector>
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00571ade_pair.h"

// The trees and their shared members are declared in unsorted/fn_007133b0_tree.h; empty lines keep
// the line numbers.
#include "unsorted/fn_007133b0_tree.h"
#include "unsorted/fn_0042da9a_iterator.h"
#include "unsorted/fn_005727a2_map.h"

// The library's tree insert, which the original expands in the map's (0x007060e0).
// MATCH-ONLY: a specialization that calls the node insertion (0x005727a2) and the iterator's step
// back (0x0042dcfb) by the names their addresses have.
template<> inline fn_007061d0_tree::_Pairib fn_007061d0_tree::insert( const value_type& _V )
{
	typedef iterator (fn_007061d0_tree::*iInsert)( _Nodeptr, _Nodeptr, const value_type& );
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( ( this->*(iInsert)&fn_005727a2_map::fn_005727a2 )( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( ( this->*(iInsert)&fn_005727a2_map::fn_005727a2 )( _X, _Y, _V ), true ) );
	else
		( (fn_0042da9a_iterator *)&_P )->fn_0042dcfb();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( ( this->*(iInsert)&fn_005727a2_map::fn_005727a2 )( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
// MATCH-ONLY: the value's destructor (0x0070ca70) carries the name of the storage's block map, whose
// value is 8-byte aligned; the pack keeps this tree's value at +0xc.
#pragma pack(push, 4)
struct fn_00706fa0_Node
{
    fn_00706fa0_Node* left;
    fn_00706fa0_Node* parent;
    fn_00706fa0_Node* right;
    std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> value;
};
#pragma pack(pop)

class fn_00706fa0_Tree
{
public:
    int field_0;
    int field_4;
    fn_00706fa0_Node* field_8;
    void fn_00706fa0(fn_00706fa0_Node* node);
};

// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x00706010
template<> inline nDatabase::tDatabase::tLockInfo& std::deque<nDatabase::tDatabase::tLockInfo>::iterator::operator*() const
{
	size_type block = _Idx / _Blocksize;
	size_type index = _Idx - block * _Blocksize;
	if ( _Cont->_Mapsize <= block )
	{
		block -= _Cont->_Mapsize;
	}
	return _Cont->_Map[block][index];
}

// FUNCTION: STARFLEETOP 0x00706040
template<> inline bool std::deque<nDatabase::tDatabase::tLockInfo>::iterator::operator==( const std::deque<nDatabase::tDatabase::tLockInfo>::iterator& _X ) const
{
	return ( _Cont == _X._Cont && _Idx == _X._Idx );
}

// MATCH-ONLY: makes VC6 emit the two copies above out of line.
#pragma inline_depth( 0 )
void fn_emit_00706010( std::deque<nDatabase::tDatabase::tLockInfo>::iterator it )
{
	*it;
	it == it;
}
#pragma inline_depth()

// The library's copy constructor of that tree's value, the vector of database objects.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00706070
template<> std::vector<nDatabase::tDatabaseObject*>::vector(const std::vector<nDatabase::tDatabaseObject*>& _X)
	: allocator(_X.allocator)
{
	_First = allocator.allocate(_X.size(), (void*)0);
	_Last = _Ucopy(_X.begin(), _X.end(), _First);
	_End = _Last;
}

// MATCH-ONLY: exists only to make this unit emit the copy constructor above out of line; not a
// function of the original.
#pragma inline_depth( 0 )
void fn_emit_00706070( const std::vector<nDatabase::tDatabaseObject*>& v )
{
	std::vector<nDatabase::tDatabaseObject*> copy( v );
}
#pragma inline_depth()

// The library's map insert (<map>), with the tree's expanded.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x007060e0
template<> std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Pairib std::map<long, std::vector<nDatabase::tDatabaseObject*> >::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: makes VC6 emit the insert above out of line.
#pragma inline_depth( 0 )
void fn_emit_007060e0( std::map<long, std::vector<nDatabase::tDatabaseObject*> >& objects, const std::map<long, std::vector<nDatabase::tDatabaseObject*> >::value_type& value )
{
	objects.insert( value );
}
#pragma inline_depth()

// The library's range erase of that tree.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x007061d0
template<> fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// MATCH-ONLY: makes VC6 emit the range erase above out of line.
template class std::_Tree<long, std::pair<const long, std::vector<nDatabase::tDatabaseObject*> >, std::map<long, std::vector<nDatabase::tDatabaseObject*> >::_Kfn, std::less<long>, std::allocator<std::vector<nDatabase::tDatabaseObject*> > >;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00706280
template<> inline std::pair<const long, std::vector<nDatabase::tDatabaseObject*> >::pair( const long& _V1, const std::vector<nDatabase::tDatabaseObject*>& _V2 )
	: first(_V1), second(_V2)
{}

// MATCH-ONLY: makes VC6 emit the constructor above out of line.
#pragma inline_depth( 0 )
void fn_emit_00706280( const long& id, const std::vector<nDatabase::tDatabaseObject*>& v )
{
	std::pair<const long, std::vector<nDatabase::tDatabaseObject*> > value( id, v );
}
#pragma inline_depth()

// The same insert, for the map from IDs to database objects.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x007062f0
template<> std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::_Pairib std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// The library's range erase of that map's tree.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the subtree erase is
// written out, as the original expands it once here and calls its copy (0x00706fa0) for the rest.
// HYPOTHESIS: every byte agrees; the one difference is the name of that copy, claimed below as
// fn_00706fa0_Tree::fn_00706fa0, which 0x00703be0 calls as this tree's _Erase.
// FUNCTION: STARFLEETOP 0x007063e0
template<> fn_007133b0_tree::iterator fn_007133b0_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_00706fa0_Tree *)this )->fn_00706fa0( (fn_00706fa0_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			_Destval( &_Value( _X ) );
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// MATCH-ONLY: makes VC6 emit the insert and the range erase above out of line.
#pragma inline_depth( 0 )
void fn_emit_007062f0( std::map<nDatabase::tID, nDatabase::tDatabaseObject*>& objects, const std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::value_type& value )
{
	objects.insert( value );
}
void fn_emit_007063e0( fn_007133b0_tree& tree, fn_007133b0_tree::iterator first, fn_007133b0_tree::iterator last )
{
	tree.erase( first, last );
}
#pragma inline_depth()

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00706490
template<> inline std::deque<nDatabase::tDatabase::tLockInfo>::iterator std::deque<nDatabase::tDatabase::tLockInfo>::iterator::operator-( ptrdiff_t _N ) const
{
	iterator _Tmp = *this;
	return ( _Tmp -= _N );
}

// MATCH-ONLY: makes VC6 emit the operator above out of line.
#pragma inline_depth( 0 )
void fn_emit_00706490( std::deque<nDatabase::tDatabase::tLockInfo>::iterator it )
{
	it - 1;
}
#pragma inline_depth()

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x007064b0
template<> fn_007061d0_tree::iterator fn_007061d0_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// The library's subtree erase of the same tree; empty lines keep the line numbers.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
















// FUNCTION: STARFLEETOP 0x00706890
template<> void fn_007061d0_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}


// The library's tree insert, for the map from IDs to database objects.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, because the
// map's insert (0x007062f0) expands it.
// FUNCTION: STARFLEETOP 0x007068d0
template<> inline fn_007133b0_tree::_Pairib fn_007133b0_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		--_P;
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// MATCH-ONLY: makes VC6 emit the insert above out of line.
#pragma inline_depth( 0 )
void fn_emit_007068d0( fn_007133b0_tree& tree, const fn_007133b0_tree::value_type& value )
{
	tree.insert( value );
}
#pragma inline_depth()

// The library's single-element tree erase, for the map from IDs to database objects: the node's value is
// an ID and four bytes (its colour is at +0x20), and the step it calls is that map's (0x007133b0).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00706af0
template<> fn_007133b0_tree::iterator fn_007133b0_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x00706ed0
template<> fn_007133b0_tree::const_iterator fn_007133b0_tree::lower_bound( const nDatabase::tID& _Kv ) const
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Key( _X ), _Kv ) )
			_X = _Right( _X );
		else
			_Y = _X, _X = _Left( _X );
	return ( const_iterator( _Y ) );
}

// MATCH-ONLY: makes VC6 emit the search above out of line.
#pragma inline_depth( 0 )
void fn_emit_00706ed0( const fn_007133b0_tree& tree, const nDatabase::tID& id )
{
	tree.lower_bound( id );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00706f20
template<> fn_007133b0_tree::_Pairii fn_007133b0_tree::equal_range( const nDatabase::tID& _Kv )
{
	_Nodeptr _X = _Root();
	_Nodeptr _U = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Kv, _Key( _X ) ) )
			_U = _X, _X = _Left( _X );
		else
			_X = _Right( _X );
	_X = _Root();
	_Nodeptr _L = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Key( _X ), _Kv ) )
			_X = _Right( _X );
		else
			_L = _X, _X = _Left( _X );
	return ( _Pairii( iterator( _L ), iterator( _U ) ) );
}

// FUNCTION: STARFLEETOP 0x00706fa0
void fn_00706fa0_Tree::fn_00706fa0(fn_00706fa0_Node* node)
{
    for (fn_00706fa0_Node* y = node; y != field_8; node = y) {
        fn_00706fa0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

// MATCH-ONLY: the rotations that the original shares between its trees (0x00613b70, 0x006d3d60), by the
// names their addresses have; they are protected, hence the class.
typedef std::map<char, long>::_Imp fn_00613b70_tree;
class fn_00706fe0_shared : public fn_00613b70_tree
{
public:
	typedef _Nodeptr	nodeptr;
	using fn_00613b70_tree::_Lrotate;
	using fn_00613b70_tree::_Rrotate;
};

// The library's node insertion for the map from IDs to database objects.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, because the
// tree's insert (0x007068d0) expands it once.
// FUNCTION: STARFLEETOP 0x00706fe0
template<> inline fn_007133b0_tree::iterator fn_007133b0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	std::_Construct( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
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
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					( (fn_00706fe0_shared *)this )->_Lrotate( (fn_00706fe0_shared::nodeptr)_X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				( (fn_00706fe0_shared *)this )->_Rrotate( (fn_00706fe0_shared::nodeptr)_Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					( (fn_00706fe0_shared *)this )->_Rrotate( (fn_00706fe0_shared::nodeptr)_X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				( (fn_00706fe0_shared *)this )->_Lrotate( (fn_00706fe0_shared::nodeptr)_Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}
