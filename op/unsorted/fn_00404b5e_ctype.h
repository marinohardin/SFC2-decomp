//	fn_00404b5e_ctype.h: the library's use_facet for ctype<char>, declared only.
// Evidence:  library (STL); 0x00404b5e is claimed in fn_00404000.cpp

#ifndef fn_00404b5e_ctype_h
#define fn_00404b5e_ctype_h 1

#include <xlocale>

// MATCH-ONLY: declared before the stream headers, whose inline functions use it, so that the including
// unit emits no copy: with it come the library's ctype<char> constructor and _Init, which 0x0074c811
// would be bound to instead of the claimed 0x00404d6e.
namespace std
{
template<> const ctype<char>& use_facet( const locale&, const ctype<char>*, bool );
}

#endif	// fn_00404b5e_ctype_h
