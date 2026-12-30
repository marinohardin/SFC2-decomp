//	fn_00755dfa_init.h: the initialisers of the narrow time_get and money punctuation facets.
// Evidence:  library (STL); the units fn_00754000.cpp to fn_00756000.cpp each emit them

#ifndef fn_00755dfa_init_h
#define fn_00755dfa_init_h 1

#include <limits.h>
#include "unsorted/fn_00754586_facets.h"

char* fn_004069bb(const char* s);

// MATCH-ONLY: inline, so that every unit that emits them compiles the claimed copies. Included at the end
// of a unit: a constructor that sees a body would expand it.

// HYPOTHESIS: the day and month names, copied for the facet.
// FUNCTION: STARFLEETOP 0x00755dfa
template<> inline void std::time_get<char, fn_00754586_Iter>::_Init(const std::_Locinfo& info)
{
	// MATCH-ONLY: the narrow copy at 0x004069bb is claimed with one parameter, but
	// this caller passes the null type tag as the library's _Maklocstr does.
	_Days = ((char* (*)(const char*, char*))fn_004069bb)(info._Getdays(), (char*)0);
	_Months = ((char* (*)(const char*, char*))fn_004069bb)(info._Getmonths(), (char*)0);
}

// FUNCTION: STARFLEETOP 0x00755f92
template<> inline void std::_Mpunct<char>::_Init(const std::_Locinfo& info)
{
	const lconv* conventions = info._Getlconv();
	_Mdp = conventions->mon_decimal_point[0];
	_Mks = conventions->mon_thousands_sep[0];
	// MATCH-ONLY: the narrow copy at 0x004069bb is claimed with one parameter, but
	// this caller passes the null type tag as the library's _Maklocstr does.
	_Mgr = ((char* (*)(const char*, char*))fn_004069bb)(conventions->mon_grouping, (char*)0);
	_Mcs = ((char* (*)(const char*, char*))fn_004069bb)(_Ifl ? conventions->int_curr_symbol
		: conventions->currency_symbol, (char*)0);
	_Mps = ((char* (*)(const char*, char*))fn_004069bb)(conventions->p_sign_posn < 0
		|| 4 < conventions->p_sign_posn ? "" : conventions->positive_sign, (char*)0);
	_Mns = ((char* (*)(const char*, char*))fn_004069bb)(conventions->n_sign_posn < 0
		|| 4 < conventions->n_sign_posn ? "-" : conventions->negative_sign, (char*)0);
	_Mfd = _Ifl ? conventions->int_frac_digits : conventions->frac_digits;
	if (_Mfd < 0 || CHAR_MAX <= _Mfd)
		_Mfd = 0;
	_Makpat(_Mpf, conventions->p_sep_by_space, conventions->p_cs_precedes, conventions->p_sign_posn);
	_Makpat(_Mnf, conventions->n_sep_by_space, conventions->n_cs_precedes, conventions->n_sign_posn);
}

#endif	// fn_00755dfa_init_h
