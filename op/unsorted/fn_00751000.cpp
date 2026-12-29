// Unit:      unsorted/fn_00751000.cpp
// Functions: 0x0075121e to 0x00751e16, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0055d1a4_string.h"
#include <locale>

// FUNCTION: STARFLEETOP 0x007514cc
template<> std::wstring std::numpunct<wchar_t>::truename() const
{
	return do_truename();
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x007514cc.
template class std::numpunct<wchar_t>;

// FUNCTION: STARFLEETOP 0x00751540
template<> void std::messages<wchar_t>::_Init( const std::_Locinfo& info )
{
	_No = std::_Maklocstr( info._Getno(), (wchar_t*)0 );
	_Yes = std::_Maklocstr( info._Getyes(), (wchar_t*)0 );
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x00751540.
template class std::messages<wchar_t>;
