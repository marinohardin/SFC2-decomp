//	fn_00404b5e_ctype.h: the library's use_facet for ctype<char>, forwarded to its claimed name.
// Evidence:  library (STL); 0x00404b5e is claimed in fn_00404000.cpp

#ifndef fn_00404b5e_ctype_h
#define fn_00404b5e_ctype_h 1

#include <xlocale>

const std::ctype<char>& __cdecl fn_00404b5e( const std::locale& loc, const std::ctype<char>*, bool classic );

// MATCH-ONLY: specialized before the stream headers, whose inline functions use it, so that the including
// unit emits no copy of the library's: with it come the library's ctype<char> constructor and _Init, which
// 0x0074c811 would be bound to instead of the claimed 0x00404d6e.
namespace std
{
template<> inline const ctype<char>& use_facet( const locale& loc, const ctype<char>*, bool classic )
{
	return fn_00404b5e( loc, 0, classic );
}
}

#endif	// fn_00404b5e_ctype_h
