//	fn_006fcc80_string.h: the string's copy constructor as the allocator list's _Xran (0x006fcc80) expands it.
// Evidence:  library (STL)

#ifndef fn_006fcc80_string_h
#define fn_006fcc80_string_h 1

#include <xstring>

// MATCH-ONLY: the library's copy constructor, with the call of _Tidy( false ) that the original keeps
// where the header's _Tidy() is expanded. For the two units that emit _Xran, before the exception classes.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& _X )
	: allocator( _X.allocator )
{
	_Tidy( false ), assign( _X, 0, npos );
}

#endif	// fn_006fcc80_string_h
