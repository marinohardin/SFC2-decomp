// Unit:      unsorted/fn_0070D000.cpp
// Functions: 0x0070d180 to 0x0070de70, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_0070d680_tree.h"

extern "C" int atexit(void (*func)(void));

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_0070d560_tree;

// MATCH-ONLY: the library's members below are written out as specializations so that each claim
// has a line of its own; inline, so that other units may emit their own copies.
// FUNCTION: STARFLEETOP 0x0070d180
template<> inline fn_0070d560_tree::iterator fn_0070d560_tree::erase( iterator _P )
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

// FUNCTION: STARFLEETOP 0x0070d560
template<> inline fn_0070d560_tree::_Pairii fn_0070d560_tree::equal_range( const nDatabase::tID& _Kv )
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

// FUNCTION: STARFLEETOP 0x0070d5e0
template<> inline void fn_0070d560_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

// FUNCTION: STARFLEETOP 0x0070d620
template<> inline void fn_0070d560_tree::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: taking the addresses makes this unit emit the inline members.
typedef fn_0070d560_tree::iterator ( fn_0070d560_tree::*fn_0070d180_member )( fn_0070d560_tree::iterator );

fn_0070d180_member fn_emit_0070d180()
{
	return &fn_0070d560_tree::erase;
}

typedef fn_0070d560_tree::_Pairii ( fn_0070d560_tree::*fn_0070d560_member )( const nDatabase::tID& );

fn_0070d560_member fn_emit_0070d560()
{
	return &fn_0070d560_tree::equal_range;
}

// MATCH-ONLY: taking the addresses, which only a derived class may, makes this unit emit the other
// two inline members above.
struct fn_0070d560_access : public fn_0070d560_tree
{
	typedef void ( fn_0070d560_tree::*tErase )( _Nodeptr );
	typedef void ( fn_0070d560_tree::*tInit )();

	static tErase fn_emit_0070d5e0();
	static tInit fn_emit_0070d620();
};

fn_0070d560_access::tErase fn_0070d560_access::fn_emit_0070d5e0()
{
	return &fn_0070d560_access::_Erase;
}

fn_0070d560_access::tInit fn_0070d560_access::fn_emit_0070d620()
{
	return &fn_0070d560_access::_Init;
}

typedef std::vector<nDatabase::tStreamDatabaseStorage::tBlock> fn_0070dc60_vector;

// The library's _Construct for one block, which the members below call; defined at 0x0070dd70.
namespace std
{
template<> inline void _Construct( nDatabase::tStreamDatabaseStorage::tBlock* _P,
	const nDatabase::tStreamDatabaseStorage::tBlock& _V );
}

// The two members the insert expands; defined at 0x0070dc60 and 0x0070dca0.
template<> inline fn_0070dc60_vector::iterator fn_0070dc60_vector::_Ucopy( const_iterator _F, const_iterator _L, iterator _P );
template<> inline void fn_0070dc60_vector::_Ufill( iterator _F, size_type _N, const nDatabase::tStreamDatabaseStorage::tBlock& _X );

// FUNCTION: STARFLEETOP 0x0070d6d0
template<> inline void fn_0070dc60_vector::insert( iterator _P, size_type _M, const nDatabase::tStreamDatabaseStorage::tBlock& _X )
{
	if ( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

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

// FUNCTION: STARFLEETOP 0x0070dc20
template<> inline fn_0070d560_tree::_Nodeptr fn_0070d560_tree::_Min( _Nodeptr _P )
{
	while ( !_Isnil( _Left( _P ) ) )
		_P = _Left( _P );
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x0070dc40
template<> inline fn_0070d560_tree::_Nodeptr fn_0070d560_tree::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// FUNCTION: STARFLEETOP 0x0070dc60
template<> inline fn_0070dc60_vector::iterator fn_0070dc60_vector::_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
{
	for ( ; _F != _L; ++_P, ++_F )
		allocator.construct( _P, *_F );
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x0070dca0
template<> inline void fn_0070dc60_vector::_Ufill( iterator _F, size_type _N, const nDatabase::tStreamDatabaseStorage::tBlock& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		allocator.construct( _F, _X );
}

// FUNCTION: STARFLEETOP 0x0070dcd0
template<> inline void fn_0070d560_tree::iterator::_Dec()
{
	if ( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if ( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

namespace std
{
// FUNCTION: STARFLEETOP 0x0070dd30
template<> inline nDatabase::tStreamDatabaseStorage::tBlock* copy( nDatabase::tStreamDatabaseStorage::tBlock* _F,
	nDatabase::tStreamDatabaseStorage::tBlock* _L, nDatabase::tStreamDatabaseStorage::tBlock* _X )
{
	for ( ; _F != _L; ++_X, ++_F )
		*_X = *_F;
	return ( _X );
}

// FUNCTION: STARFLEETOP 0x0070dd70
template<> inline void _Construct( nDatabase::tStreamDatabaseStorage::tBlock* _P,
	const nDatabase::tStreamDatabaseStorage::tBlock& _V )
{
	new ( (void*)_P ) nDatabase::tStreamDatabaseStorage::tBlock( _V );
}

// FUNCTION: STARFLEETOP 0x0070dd90
template<> inline void _Construct( pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >* _P,
	const pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >& _V )
{
	new ( (void*)_P ) pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >( _V );
}

// FUNCTION: STARFLEETOP 0x0070ddd0
template<> inline void _Distance( fn_0070d560_tree::iterator _F, fn_0070d560_tree::iterator _L, unsigned int& _N,
	bidirectional_iterator_tag )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

// MATCH-ONLY: taking the addresses makes this unit emit the inline members and functions above.
struct fn_0070dc20_access : public fn_0070d560_tree
{
	typedef _Nodeptr ( *tMin )( _Nodeptr );
	typedef _Nodeptr ( fn_0070d560_tree::*tBuynode )( _Nodeptr, char );

	static tMin fn_emit_0070dc20();
	static tBuynode fn_emit_0070dc40();

	typedef iterator ( fn_0070d560_tree::*tInsert )( _Nodeptr, _Nodeptr, const value_type& );

	static tInsert fn_emit_0070d9d0();
};

fn_0070dc20_access::tInsert fn_0070dc20_access::fn_emit_0070d9d0()
{
	return &fn_0070dc20_access::_Insert;
}

fn_0070dc20_access::tMin fn_0070dc20_access::fn_emit_0070dc20()
{
	return &fn_0070dc20_access::_Min;
}

fn_0070dc20_access::tBuynode fn_0070dc20_access::fn_emit_0070dc40()
{
	return &fn_0070dc20_access::_Buynode;
}

typedef void ( fn_0070dc60_vector::*fn_0070d6d0_member )( fn_0070dc60_vector::iterator, fn_0070dc60_vector::size_type,
	const nDatabase::tStreamDatabaseStorage::tBlock& );

fn_0070d6d0_member fn_emit_0070d6d0()
{
	return &fn_0070dc60_vector::insert;
}

struct fn_0070dc60_access : public fn_0070dc60_vector
{
	typedef iterator ( fn_0070dc60_vector::*tUcopy )( const_iterator, const_iterator, iterator );
	typedef void ( fn_0070dc60_vector::*tUfill )( iterator, size_type, const nDatabase::tStreamDatabaseStorage::tBlock& );

	static tUcopy fn_emit_0070dc60();
	static tUfill fn_emit_0070dca0();
};

fn_0070dc60_access::tUcopy fn_0070dc60_access::fn_emit_0070dc60()
{
	return &fn_0070dc60_access::_Ucopy;
}

fn_0070dc60_access::tUfill fn_0070dc60_access::fn_emit_0070dca0()
{
	return &fn_0070dc60_access::_Ufill;
}

typedef void ( fn_0070d560_tree::iterator::*fn_0070dcd0_member )();

fn_0070dcd0_member fn_emit_0070dcd0()
{
	return &fn_0070d560_tree::iterator::_Dec;
}

#pragma inline_depth( 0 )
void fn_emit_0070dd30( nDatabase::tStreamDatabaseStorage::tBlock* first,
	nDatabase::tStreamDatabaseStorage::tBlock* last, nDatabase::tStreamDatabaseStorage::tBlock* result )
{
	std::copy( first, last, result );
}

// MATCH-ONLY: these calls make this unit emit the three inline functions above, which nothing
// else here calls out of line.
void fn_emit_0070dd70( nDatabase::tStreamDatabaseStorage::tBlock* where,
	const nDatabase::tStreamDatabaseStorage::tBlock& value )
{
	std::_Construct( where, value );
}

void fn_emit_0070dd90( std::pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >* where,
	const std::pair< const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >& value )
{
	std::_Construct( where, value );
}

void fn_emit_0070ddd0( fn_0070d560_tree::iterator first, fn_0070d560_tree::iterator last, unsigned int& count )
{
	std::_Distance( first, last, count, std::bidirectional_iterator_tag() );
}
#pragma inline_depth()

// MATCH-ONLY: and the increment, defined in the header above.
typedef void ( fn_0070d560_tree::iterator::*fn_0070d680_member )();

fn_0070d680_member fn_emit_0070d680()
{
	return &fn_0070d560_tree::iterator::_Inc;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070de60
void fn_0070de60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070de70
void fn_0070de70()
{
	atexit(fn_004bd431);
}
