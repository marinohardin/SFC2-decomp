// Unit:      unsorted/fn_006E7E90.cpp
// Functions: 0x006e7e90 to 0x006e7fa0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: the append below expands _Grow, under the name _Grow_expanded
#define XSTRING_GROW_EXPANDED
// MATCH-ONLY: the append calls the game's _Copy (0x0046ec27). VC6 takes the header's in-class body even
// where the member is declared as a specialization, so the body goes to a second member, which nothing calls.
#include <xmemory>
#include <xutility>
#define _Copy( parameter )	_Copy( parameter ); void fn_copy_unused( parameter )
#include <xstring>
#undef _Copy

#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e4ef0_tree.h"
#include "unsorted/fn_006e7f40_ref.h"

// MATCH-ONLY: never called; VC6 compiles the library string's _Tidy here, before 0x006e7e90 calls it,
// as the original's unit had by then: with _Tidy still unknown it orders the call's argument otherwise.
void fn_006e7e90_tidy_use( std::string* text )
{
	text->~basic_string();
}

// The library's range erase for the tree of 0x006e4ef0.
// FUNCTION: STARFLEETOP 0x006e7e90
fn_006e4ef0_tree::iterator fn_006e4ef0_tree::fn_006e7e90( iterator first, iterator last )
{
	if( size() == 0 || first != begin() || last != end() )
	{
		while( first != last )
			fn_006e8090( first++ );
		return first;
	}
	else
	{
		_Erase( _Root() );
		_Root() = mNil;
		mSize = 0;
		_Lmost() = mHead;
		_Rmost() = mHead;
		return begin();
	}
}

inline fn_006e0520_owner* fn_006e7f40_addref( fn_006e0520_owner* object )
{
	InterlockedIncrement( &object->mRefCount );
	return object;
}

inline void fn_006e7f40_release( fn_006e0520_owner* object )
{
	if( InterlockedDecrement( &object->mRefCount ) <= 0 )
		delete object;
}

// FUNCTION: STARFLEETOP 0x006e7f40
fn_006e0520_owner* fn_006e7f40_ref::fn_006e7f40( fn_006e0520_owner* object )
{
	if( mPtr != object )
	{
		if( mPtr )
			fn_006e7f40_release( mPtr );
		mPtr = object ? fn_006e7f40_addref( object ) : 0;
	}
	return object;
}

// MATCH-ONLY: the header's _Grow, which the original expands in the append below.
template<> inline bool std::wstring::_Grow_expanded( size_type _N, bool _Trim )
{
	if ( max_size() < _N )
		_Xlen();
	if ( _Trim )
		_Len = 0;
	else if ( _N < _Len )
		_Len = _N;
	if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
		if ( _N == 0 )
		{
			_Tidy( true );
			return ( false );
		}
		else
		{
			_Copy( _N );
			return ( true );
		}
	if ( _N == 0 )
	{
		if ( _Trim )
			_Tidy( true );
		else if ( _Ptr != 0 )
			_Eos( 0 );
		return ( false );
	}
	else
	{
		if ( _Trim && ( _MIN_SIZE < _Res || _Res < _N ) )
		{
			_Tidy( true );
			_Copy( _N );
		}
		else if ( !_Trim && _Res < _N )
			_Copy( _N );
		return ( true );
	}
}

// The library's append.
// FUNCTION: STARFLEETOP 0x006e7fa0
template<> std::wstring& std::wstring::append( const std::wstring& _X, size_type _P, size_type _M )
{
	if( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if( _N < _M )
		_M = _N;
	if( (size_type)-1 - _Len <= _M )	// MATCH-ONLY: npos, which VC6 reads from memory in a specialization
		_Xlen();
	if( 0 < _M && _Grow_expanded( _N = _Len + _M, false ) )
	{
		std::char_traits<wchar_t>::copy( _Ptr + _Len, &_X.c_str()[_P], _M );
		_Eos( _N );
	}
	return (*this);
}

// MATCH-ONLY: a pointer to the member, so that the specialization is emitted.
std::wstring& (std::wstring::*g_fn_006e7fa0)( const std::wstring&, std::wstring::size_type, std::wstring::size_type ) = &std::wstring::append;
