//	fn_0070cf60_insert.h: the insert (0x0070cf60) of the storage's block map.

#ifndef fn_0070cf60_insert_h
#define fn_0070cf60_insert_h 1

#include <map>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"

// MATCH-ONLY: the rotations the original shares between its trees, by the names their addresses
// have; declared as specializations, so that VC6 calls them and emits no copy of them.
typedef std::map<char, long>::_Imp fn_0070cf60_charTree;
template<> void fn_0070cf60_charTree::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_0070cf60_charTree::_Rrotate( _Nodeptr _X );	// 0x006d3d60

// MATCH-ONLY: these members are protected, hence the class.
class fn_0070cf60_shared : public fn_0070cf60_charTree
{
public:
	void lrotate( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void rrotate( void* node ) { _Rrotate( (_Nodeptr)node ); }
};

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_0070cf60_tree;
class fn_0070cf60_open : public fn_0070cf60_tree
{
public:
	iterator insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
	_Pairib insertCalled( const value_type& _V );
};
// MATCH-ONLY: the library's _Insert, for the place below that expands it, with the rotations called; under
// a name of its own, or a unit that includes this emits a copy of the game's (0x0070d9d0), which expands them.
inline fn_0070cf60_tree::iterator fn_0070cf60_open::insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	_Consval( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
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
					( (fn_0070cf60_shared*)this )->lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				( (fn_0070cf60_shared*)this )->rrotate( _Parent( _Parent( _X ) ) );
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
					( (fn_0070cf60_shared*)this )->rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				( (fn_0070cf60_shared*)this )->lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// MATCH-ONLY: the library's member, written out so that the claim has a line of its own; in a header,
// because the map's insert (0x0070caa0), which stands before it in its unit, expands it.
// FUNCTION: STARFLEETOP 0x0070cf60
template<> inline fn_0070cf60_tree::_Pairib fn_0070cf60_tree::insert( const value_type& _V )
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
		return ( _Pairib( ( (fn_0070cf60_open*)this )->insertNode( _X, _Y, _V ), true ) );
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

// MATCH-ONLY: the library's insert again, for the map's, whose expansion of it calls _Insert each time.
inline fn_0070cf60_tree::_Pairib fn_0070cf60_open::insertCalled( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _V.first, _Key( _X ) );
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
	if ( key_compare( _Key( _P._Mynode() ), _V.first ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> fn_0070caa0_map;

// FUNCTION: STARFLEETOP 0x0070caa0
template<> inline fn_0070caa0_map::_Pairib fn_0070caa0_map::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = ( (fn_0070cf60_open&)_Tr ).insertCalled( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: the library's insert of the map, for its operator[], whose expansion of it calls the tree's.
class fn_0070c920_open : public fn_0070caa0_map
{
public:
	_Pairib insertTree( const value_type& _X )
	{
		_Imp::_Pairib _Ans = _Tr.insert( _X );
		return ( _Pairib( _Ans.first, _Ans.second ) );
	}
};

// FUNCTION: STARFLEETOP 0x0070c920
template<> inline nDatabase::tStreamDatabaseStorage::tBlock& fn_0070caa0_map::operator[]( const nDatabase::tID& _Kv )
{
	iterator _P = ( (fn_0070c920_open*)this )->insertTree( value_type( _Kv, nDatabase::tStreamDatabaseStorage::tBlock() ) ).first;
	return ( ( *_P ).second );
}

#endif	// fn_0070cf60_insert_h
