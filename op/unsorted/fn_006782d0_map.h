//	fn_006782d0_map.h: the map at 0x00c69280 with its insert (0x006782d0) called by its address.
//	Moved from unsorted/fn_00680270.cpp so unsorted/tCastMgr.cpp can use it.

#ifndef fn_006782d0_map_h
#define fn_006782d0_map_h 1

#include "unsorted/fn_0067b9f0_tree.h"

// MATCH-ONLY: the map's insert (0x006782d0) by its address: under its own name this unit emits a copy.
struct fn_006782d0_access : public fn_006782d0_tree { _Pairib fn_006782d0( const value_type& _V ); };
struct fn_006782d0_map : public fn_00675ec0_map
{
	int&	operator[]( const key_type& _Kv )
	{
		iterator _P = insertOne( value_type( _Kv, int() ) ).first;
		return ( (*_P).second );
	}
	_Pairib	insertOne( const value_type& _X )
	{
		_Imp::_Pairib _Ans = ( (fn_006782d0_access *)this )->fn_006782d0( _X );
		return ( _Pairib( _Ans.first, _Ans.second ) );
	}
};

#endif	// fn_006782d0_map_h
