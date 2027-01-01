//	fn_007060e0_insert.h: the insert of the tree of objects by allocator.
// Evidence:  library (STL); 0x007060e0, the map's insert, expands it

#ifndef fn_007060e0_insert_h
#define fn_007060e0_insert_h 1

#include "unsorted/fn_007133b0_tree.h"
#include "unsorted/fn_0042da9a_iterator.h"
#include "unsorted/fn_005727a2_map.h"

// The library's tree insert, which the original expands in the map's (0x007060e0).
// MATCH-ONLY: a specialization that calls the node insertion (0x005727a2) and the iterator's step
// back (0x0042dcfb) by the names their addresses have; here, for the two units that expand it.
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

#endif	// fn_007060e0_insert_h
