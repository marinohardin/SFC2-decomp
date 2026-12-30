//	fn_0055d1a4_string.h: the wide string's erase, and the class its _Freeze is claimed on.
// Evidence:  library (STL)

#ifndef fn_0055d1a4_string_h
#define fn_0055d1a4_string_h 1

#include <string>
#include <wchar.h>

// HYPOTHESIS: another instantiation's basic_string::_Freeze, with its _Grow at 0x0046eb99; the
// character type and traits are not known.
class fn_0055d1a4_string
{
public:
	void fn_0055d1a4();
	bool fn_0046eb99( unsigned int aCount, bool aTrim );

	char			f_00[4];
	unsigned char	*f_04;
	unsigned int	f_08;
};

// MATCH-ONLY: the library's _Freeze by the name 0x0055d1a4 is claimed under.
template<> inline void std::wstring::_Freeze()
{
	( (fn_0055d1a4_string*)this )->fn_0055d1a4();
}

// MATCH-ONLY: an inline specialization, so that every unit that emits it compiles the same copy and
// calls _Freeze by the name it is claimed under.
// FUNCTION: STARFLEETOP 0x0055d0ee
template<> inline std::wstring& std::wstring::erase( size_type _P0, size_type _M )
{
	if( _Len < _P0 )
		_Xran();
	if( _Len - _P0 < _M )
		_M = _Len - _P0;
	if( 0 < _M )
	{
		((fn_0055d1a4_string*)this)->fn_0055d1a4();
		std::char_traits<wchar_t>::move( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
		size_type _N;
		if( _Grow( _N = _Len - _M ) )
			_Eos( _N );
	}
	return (*this);
}

#endif	// fn_0055d1a4_string_h
