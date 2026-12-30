//	fn_0055d1cb_append.h: the wide string's append of a repeated character.
// Evidence:  library (STL); 0x0055d1cb is claimed in fn_0055D000.cpp

#ifndef fn_0055d1cb_append_h
#define fn_0055d1cb_append_h 1

#include <string>

// MATCH-ONLY: written as fn_0055D000.cpp and fn_00751000.cpp write it, so that the copy an including unit
// compiles equals the original's: the header's own body reads npos from memory.
template<> inline std::wstring& std::wstring::append( size_type _M, wchar_t _C )
{
	if( (size_type)-1 - _Len <= _M )
		_Xlen();
	size_type _N;
	if( 0 < _M && _Grow( _N = _Len + _M ) )
	{
		std::char_traits<wchar_t>::assign( _Ptr + _Len, _M, _C );
		_Eos( _N );
	}
	return (*this);
}

#endif	// fn_0055d1cb_append_h
