//	fn_00754586_facets.h: the narrow facet members written out in fn_00754000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00754586_facets_h
#define fn_00754586_facets_h 1

#include <locale>
#include <string.h>
#include <string>

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_00754586_Iter;

// The library's _Getloctxt, by the name 0x0040619c is claimed under in fn_00406000.cpp.
int fn_0040619c(fn_00754586_Iter& _F, fn_00754586_Iter& _L, size_t _N, const char* _S);

// Defined in fn_00754000.cpp, those of time_get in fn_00754a9f_time_get.h.
template<> inline std::string std::collate<char>::do_transform(const char*, const char*) const;
template<> inline std::string std::messages<char>::do_get(catalog, int, int, const std::string&) const;
template<> inline std::string std::_Mpunct<char>::do_negative_sign() const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_time(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_date(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_weekday(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_monthname(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_year(fn_00754586_Iter,
	fn_00754586_Iter, std::ios_base&, std::ios_base::iostate&, tm*) const;

// Defined in fn_00754000.cpp (0x00754f72).
template<> void std::messages<char>::_Init(const std::_Locinfo&);

// Defined in fn_00755000.cpp (0x00755dba).
template<> std::_Mpunct<char>::_Mpunct(const std::_Locinfo&, size_t, bool);

// Defined in fn_00755000.cpp (0x00755e2d).
template<> std::ios_base::iostate __cdecl std::time_get<char, fn_00754586_Iter>::_Getint(
	fn_00754586_Iter&, fn_00754586_Iter&, int, int, int&);

// Defined in fn_00756000.cpp (0x00756787).
template<> std::messages<char>::messages(size_t);

// Defined in fn_00755dfa_init.h (0x00755dfa, 0x00755f92).
template<> inline void std::time_get<char, fn_00754586_Iter>::_Init(const std::_Locinfo&);
template<> inline void std::_Mpunct<char>::_Init(const std::_Locinfo&);

typedef std::ostreambuf_iterator<char, std::char_traits<char> > fn_007547af_Iter;

#ifndef fn_007545f7_money_get_h	// that header declares the class and its members itself
// The library's own, at 0x00754f9a.
template<> std::string std::money_get<char, fn_00754586_Iter>::_Getmfld(
	fn_00754586_Iter&, fn_00754586_Iter&, bool, std::ios_base&) const;
#endif

// Defined in fn_00755000.cpp (0x0075580f).
template<> fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::_Putmfld(
	fn_007547af_Iter, bool, std::ios_base&, char, bool, std::string) const;

extern const char g_007bd82c[];
extern const char g_007bd834[];

// HYPOTHESIS: 0x00755f92 requests a positive and a negative pattern.
// The last selector advances a single byte, even though four bytes
// are copied for each pattern.
// MATCH-ONLY: inline, so that every unit that emits it compiles the claimed copy.
// FUNCTION: STARFLEETOP 0x0075606c
template<> inline void std::_Mpunct<char>::_Makpat(std::money_base::pattern& pat,
	char space, char precedes, char pos)
{
	const char* source;
	if (!_Ifl && !(space & 0xfe) && !(precedes & 0xfe)
		&& 0 <= pos && pos <= 4)
		source = g_007bd834 + (space == 1 ? 40 : 0) + (precedes == 1 ? 20 : 0) + pos;
	else
		source = g_007bd82c;
	memcpy(&pat, source, 4);
}

// Defined in fn_00754000.cpp.
#ifndef fn_007545f7_money_get_h
template<> inline fn_00754586_Iter std::money_get<char, fn_00754586_Iter>::do_get(fn_00754586_Iter,
	fn_00754586_Iter, bool, std::ios_base&, std::ios_base::iostate&, long double&) const;
template<> inline fn_00754586_Iter std::money_get<char, fn_00754586_Iter>::do_get(fn_00754586_Iter,
	fn_00754586_Iter, bool, std::ios_base&, std::ios_base::iostate&, std::string&) const;
#endif
template<> inline fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter,
	bool, std::ios_base&, char, long double) const;
template<> inline fn_007547af_Iter std::money_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter,
	bool, std::ios_base&, char, const std::string&) const;
template<> inline fn_007547af_Iter std::time_put<char, fn_007547af_Iter>::do_put(fn_007547af_Iter,
	std::ios_base&, const tm*, char, char) const;

#endif // fn_00754586_facets_h
