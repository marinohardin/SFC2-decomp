//	fn_0070d9d0_insert.h: the node insertion of the storage's block map, for the units that emit a copy.
// Evidence:  library (STL)

#ifndef fn_0070d9d0_insert_h
#define fn_0070d9d0_insert_h 1

#include <map>
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_0070d560_tree;
// The library's _Construct for one pair, which the insert calls; defined at 0x0070dd90.
namespace std
{
template<> inline void _Construct( pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >* _P,
	const pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >& _V );
}

// FUNCTION: STARFLEETOP 0x0070d9d0
template<> inline fn_0070d560_tree::iterator fn_0070d560_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	_Consval( &_Value( _Z ), _V );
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
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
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
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}


#endif	// fn_0070d9d0_insert_h
