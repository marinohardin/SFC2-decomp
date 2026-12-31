//	fn_007514e3_init.h: the wide numpunct's initialiser.
// Evidence:  library (STL); the units fn_0074E544.cpp, fn_00750000.cpp and fn_00751000.cpp each emit it

#ifndef fn_007514e3_init_h
#define fn_007514e3_init_h 1

#include <locale>
#include <wchar.h>

char* fn_004069bb( const char* s );

// The wide _Maklocstr specialization is defined at 0x007535df in fn_00753000.cpp.
namespace std
{
template<> wchar_t* __cdecl _Maklocstr( const char*, wchar_t* );
}

// MATCH-ONLY: inline, so that every unit that emits it compiles the claimed copy. Included at the end of
// a unit that constructs the facet: a constructor that sees the body would expand it.
// MATCH-ONLY: the narrow copy at 0x004069bb is claimed with one parameter, but
// this caller passes the null type tag as the library's _Maklocstr does.
// FUNCTION: STARFLEETOP 0x007514e3
template<> inline void std::numpunct<wchar_t>::_Init( const std::_Locinfo& info )
{
	const lconv* conventions = info._Getlconv();
	_Dp = btowc( conventions->decimal_point[0] );
	_Ks = btowc( conventions->thousands_sep[0] );
	_Gr = ((char* (*)( const char*, char* ))fn_004069bb)( conventions->grouping, (char*)0 );
	_Nf = std::_Maklocstr( info._Getfalse(), (wchar_t*)0 );
	_Nt = std::_Maklocstr( info._Gettrue(), (wchar_t*)0 );
}

#endif	// fn_007514e3_init_h
