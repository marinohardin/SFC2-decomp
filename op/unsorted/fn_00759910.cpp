// Unit:      unsorted/fn_00759910.cpp
// Functions: 0x00759910 to 0x00759e60, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "Tiger/tgfsys.h"

// FUNCTION: STARFLEETOP 0x00759910
template<> std::vector<tDir>::size_type std::vector<tDir>::size() const
{
	return _First == 0 ? 0 : _Last - _First;
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
#pragma inline_depth( 0 )
unsigned int fn_emit_00759910( const std::vector<tDir>& dirs )
{
	return dirs.size();
}
#pragma inline_depth()

namespace std { template<> inline void _Construct( tDir* _P, const tDir& _V ); }

// The members and algorithms the inserts call, defined further down.
template<> std::vector<tDir>::iterator std::vector<tDir>::_Ucopy( const_iterator first, const_iterator last, iterator out );
template<> void std::vector<tDir>::_Ufill( iterator out, size_type count, const tDir& value );
namespace std
{
template<> void fill( tDir* first, tDir* last, const tDir& value );
template<> tDir* copy_backward( tDir* first, tDir* last, tDir* out );
}

// MATCH-ONLY: the original's linker folded the vectors' _Destroy into 0x006dfe40, which the symbol
// table knows by another element type; this names it by that type.
class tCoopThread;
template<> void std::vector<tCoopThread*>::_Destroy( iterator _F, iterator _L );	// 0x006dfe40
struct fn_00759930_pointers : public std::vector<tCoopThread*>
{
	friend class std::vector<tDir>;
};

// The library's insert of _M values (<vector>) and its helpers, as 0x00759b00 expands them.
// MATCH-ONLY: written out, so that VC6 expands every helper and calls only _Construct.
struct fn_00759930_open : public std::vector<tDir>
{
	__forceinline size_type openSize() const { return _First == 0 ? 0 : _Last - _First; }
	__forceinline static iterator openUcopy( const_iterator _F, const_iterator _L, iterator _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			std::_Construct( _P, *_F );
		return _P;
	}
	__forceinline static void openUfill( iterator _F, size_type _N, const tDir& _X )
	{
		for ( ; 0 < _N; --_N, ++_F )
			std::_Construct( _F, _X );
	}
	__forceinline static void openFill( iterator _F, iterator _L, const tDir& _X )
	{
		for ( ; _F != _L; ++_F )
			*_F = _X;
	}
	__forceinline static iterator openCopyBackward( iterator _F, iterator _L, iterator _P )
	{
		while ( _F != _L )
			*--_P = *--_L;
		return _P;
	}
	// The counted insert as its own copy has it, with every helper expanded.
	__forceinline void openInsertAll( iterator _P, size_type _M, const tDir& _X )
	{
		if ( _End - _Last < _M )
		{
			size_type _N = openSize() + ( _M < openSize() ? openSize() : _M );
			iterator _S = allocator.allocate( _N, (void*)0 );
			iterator _Q = openUcopy( _First, _P, _S );
			openUfill( _Q, _M, _X );
			openUcopy( _P, _Last, _Q + _M );
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + openSize() + _M;
			_First = _S;
		}
		else if ( _Last - _P < _M )
		{
			openUcopy( _P, _Last, _P + _M );
			openUfill( _Last, _M - ( _Last - _P ), _X );
			openFill( _P, _Last, _X );
			_Last += _M;
		}
		else if ( 0 < _M )
		{
			openUcopy( _Last - _M, _Last, _Last );
			openCopyBackward( _P, _Last - _M, _Last );
			openFill( _P, _P + _M, _X );
			_Last += _M;
		}
	}
};

// The library's insert of one value, with its insert of _M values expanded for _M = 1.
// MATCH-ONLY: that, allocate, the first _Ucopy, the first _Ufill and all but the last size() are
// written out, as the original expands them; at depth 0 the rest stay calls, as in the original.
#pragma inline_depth( 0 )

// FUNCTION: STARFLEETOP 0x00759930
template<> std::vector<tDir>::iterator std::vector<tDir>::insert( iterator _P, const tDir& _X )
{
	size_type _O = _P - _First;
	const size_type _M = 1;
	if ( _End - _Last < _M )
	{
		size_type growth = _M < ( _First == 0 ? 0 : _Last - _First ) ? ( _First == 0 ? 0 : _Last - _First ) : _M;
		size_type _N = ( _First == 0 ? 0 : _Last - _First ) + growth;
		ptrdiff_t count = (ptrdiff_t)_N;
		if ( count < 0 )
			count = 0;
		iterator _S = (iterator)operator new( (size_t)count * sizeof( tDir ) );
		iterator _Q = _S;
		for ( const_iterator from = _First; from != _P; ++_Q, ++from )
			std::_Construct( _Q, *from );
		iterator out = _Q;
		for ( size_type left = _M; 0 < left; --left, ++out )
			std::_Construct( out, _X );
		_Ucopy( _P, _Last, _Q + _M );
		( (fn_00759930_pointers*)this )->_Destroy( (tCoopThread**)_First, (tCoopThread**)_Last );
		operator delete( _First );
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
	return _First + _O;
}

#pragma inline_depth()

// MATCH-ONLY: the original calls its own copy of _Construct (0x00759e20) in the two loops below.
#pragma inline_depth( 0 )

// FUNCTION: STARFLEETOP 0x00759ac0
template<> std::vector<tDir>::iterator std::vector<tDir>::_Ucopy( const_iterator first, const_iterator last, iterator out )
{
	for ( ; first != last; ++out, ++first )
		std::_Construct( out, *first );
	return out;
}

#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00759b00
template<> void std::vector<tDir>::insert( iterator _P, size_type _M, const tDir& _X )
{
	( (fn_00759930_open*)this )->openInsertAll( _P, _M, _X );
}

#pragma inline_depth( 0 )

// FUNCTION: STARFLEETOP 0x00759d90
template<> void std::vector<tDir>::_Ufill( iterator out, size_type count, const tDir& value )
{
	for ( ; 0 < count; --count, ++out )
		std::_Construct( out, value );
}

#pragma inline_depth()

// MATCH-ONLY: VC6 emits the four specializations above only where they are called.
struct fn_emit_00759ac0 : std::vector<tDir>
{
	void emit( const tDir* first, const tDir* last, tDir* out );
};

#pragma inline_depth( 0 )
void fn_emit_00759ac0::emit( const tDir* first, const tDir* last, tDir* out )
{
	_Ucopy( first, last, out );
	_Ufill( out, 1, *first );
	insert( out, *first );
	insert( out, 1, *first );
}
#pragma inline_depth()

namespace std
{

// FUNCTION: STARFLEETOP 0x00759dc0
template<> void fill( tDir* first, tDir* last, const tDir& value )
{
	for ( ; first != last; ++first )
		*first = value;
}

// FUNCTION: STARFLEETOP 0x00759df0
template<> tDir* copy_backward( tDir* first, tDir* last, tDir* out )
{
	while ( first != last )
		*--out = *--last;
	return out;
}

}

// The library's _Construct for a tDir. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x00759e20
template<> inline void std::_Construct( tDir* _P, const tDir& _V )
{
	new( _P ) tDir( _V );
}
