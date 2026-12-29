// Unit:      unsorted/fn_00750000.cpp
// Functions: 0x007500cd to 0x00750f39, 34 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <ostream>

typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0075076e_Iter;

// FUNCTION: STARFLEETOP 0x0075076e
template<> fn_0075076e_Iter& std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> >::operator=( wchar_t ch )
{
	if ( !_Sbuf || _Sbuf->sputc( ch ) == std::char_traits<wchar_t>::eof() )
		_Failed = true;
	return *this;
}

// MATCH-ONLY: VC6 inlines the iterator assignment at its call sites.
// Taking its address emits the original member at 0x0075076e out of line.
typedef fn_0075076e_Iter& ( fn_0075076e_Iter::*fn_0075076e_Assignment )( wchar_t );

fn_0075076e_Assignment fn_emit_0075076e()
{
	return &fn_0075076e_Iter::operator=;
}
