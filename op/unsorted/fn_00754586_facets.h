//	fn_00754586_facets.h: the narrow facet members written out in fn_00754000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00754586_facets_h
#define fn_00754586_facets_h 1

#include <locale>
#include <string>

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_00754586_Iter;

// The library's _Getloctxt, by the name 0x0040619c is claimed under in fn_00406000.cpp.
int fn_0040619c(fn_00754586_Iter& _F, fn_00754586_Iter& _L, size_t _N, const char* _S);

// Defined in fn_00754000.cpp.
template<> inline std::string std::messages<char>::do_get(catalog, int, int, const std::string&) const;
template<> inline std::string std::_Mpunct<char>::do_negative_sign() const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_weekday(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_monthname(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_year(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;

// Defined in fn_00755000.cpp (0x00755e2d).
template<> std::ios_base::iostate __cdecl std::time_get<char, fn_00754586_Iter>::_Getint(
	fn_00754586_Iter&, fn_00754586_Iter&, int, int, int&);

#endif // fn_00754586_facets_h
