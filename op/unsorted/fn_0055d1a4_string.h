//	fn_0055d1a4_string.h: the wide string's _Freeze and erase.
// Evidence:  library (STL)

#ifndef fn_0055d1a4_string_h
#define fn_0055d1a4_string_h 1

#include <string>
#include <wchar.h>

template<> bool std::wstring::_Grow( size_type _N, bool _Trim );	// 0x0046eb99

// MATCH-ONLY: inline specializations, so that every unit that emits them compiles the same copy.
// FUNCTION: STARFLEETOP 0x0055d1a4
template<> inline void std::wstring::_Freeze()
{
	if( _Ptr != 0 && _Refcnt( _Ptr ) != 0 )
		_Grow( _Len );
	if( _Ptr != 0 )
		_Refcnt( _Ptr ) = 0;
}

// FUNCTION: STARFLEETOP 0x0055d0ee
template<> inline std::wstring& std::wstring::erase( size_type _P0, size_type _M )
{
	if( _Len < _P0 )
		_Xran();
	if( _Len - _P0 < _M )
		_M = _Len - _P0;
	if( 0 < _M )
	{
		_Freeze();
		std::char_traits<wchar_t>::move( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
		size_type _N;
		if( _Grow( _N = _Len - _M ) )
			_Eos( _N );
	}
	return (*this);
}

#endif	// fn_0055d1a4_string_h
