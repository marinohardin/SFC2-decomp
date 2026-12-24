//	fn_00406003_append.h: the two append overloads the string operators use.
// Evidence:  0x00406003 and 0x0040ed42, claimed in unsorted/fn_00406000.cpp and unsorted/fn_0040D63F.cpp.

#if !defined( fn_00406003_append_h )
#define fn_00406003_append_h

#include <string>

// MATCH-ONLY: written as the units that claim them write them, so that the copies the including
// unit compiles equal the original's rather than the header's.
template<> inline std::string& std::string::append( const std::string& _X, size_type _P, size_type _M )
{
	if (_X.size() < _P)
		_Xran();
	size_type _N = _X.size() - _P;
	if (_N < _M)
		_M = _N;
	if (npos - _Len <= _M)
		_Xlen();
	if (0 < _M && _Grow(_N = _Len + _M))
	{
		std::char_traits<char>::copy(_Ptr + _Len, &_X.c_str()[_P], _M);
		_Eos(_N);
	}
	return (*this);
}

template<> inline std::string& std::string::append( const char* _S, size_type _M )
{
	if (npos - _Len <= _M)
		_Xlen();
	size_type _N;
	if (0 < _M && _Grow(_N = _Len + _M))
	{
		std::char_traits<char>::copy(_Ptr + _Len, _S, _M);
		_Eos(_N);
	}
	return (*this);
}

#endif
