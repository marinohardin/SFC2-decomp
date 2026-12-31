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
template<> __forceinline void fn_0070cf60_tree::_Lrotate( _Nodeptr _X )
{
	( (fn_0070cf60_shared*)this )->lrotate( _X );
}
template<> __forceinline void fn_0070cf60_tree::_Rrotate( _Nodeptr _X )
{
	( (fn_0070cf60_shared*)this )->rrotate( _X );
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

#endif	// fn_0070cf60_insert_h
