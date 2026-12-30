//	fn_0074eff0_num_get.h: std::num_get<wchar_t>'s do_get for bool, the integer, the floating and the pointer types, and what they call.
// Evidence:  vtable (the library's class; original file unknown)

#ifndef fn_0074eff0_num_get_h
#define fn_0074eff0_num_get_h 1

#include <locale>
#include <string>
#include "unsorted/fn_00402b73_Src.h"

typedef std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0074eff0_Iter;

// MATCH-ONLY: the library's getloc by the name 0x00402b73 is claimed under.
#define fn_0074eff0_getloc( stream ) ( ( (const fn_00402b73_Src&)( stream ) ).fn_00402b73() )

// The wide token matcher, defined at 0x00753413 in fn_00753000.cpp.
int fn_00753413( fn_0074eff0_Iter& first, fn_0074eff0_Iter& last, size_t count, const wchar_t* text );

// The library's members that other units define; declared so that no including unit instantiates them.
template<> bool std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> >::equal( const fn_0074eff0_Iter& ) const;
template<> int __cdecl std::num_get<wchar_t, fn_0074eff0_Iter>::_Getifld( char*, fn_0074eff0_Iter&, fn_0074eff0_Iter&, std::ios_base::fmtflags, const std::locale& );
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, bool& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, unsigned short& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, unsigned int& ) const;
template<> int __cdecl std::num_get<wchar_t, fn_0074eff0_Iter>::_Getffld( char*, fn_0074eff0_Iter&, fn_0074eff0_Iter&, const std::locale& );
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, long& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, unsigned long& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, float& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, double& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, long double& ) const;
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, std::ios_base&, std::ios_base::iostate&, void*& ) const;

#endif	// fn_0074eff0_num_get_h
