// Unit:      unsorted/fn_00755000.cpp
// Functions: 0x0075580f to 0x00755f92, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00404b5e_ctype.h"
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00406540_Iter.h"
#include <errno.h>
#include <istream>
#include <limits.h>
#include <locale>
#include <ostream>
#include <stdlib.h>
#include <wchar.h>
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_00754586_facets.h"
// fn_00756000.cpp defines the narrow money facets at 0x0075640d and 0x007564dc.
namespace std
{
template<> const moneypunct<char, false>& use_facet(
	const locale&, const moneypunct<char, false>*, bool );
template<> const moneypunct<char, true>& use_facet(
	const locale&, const moneypunct<char, true>*, bool );
}

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_00755e2d_Iter;
char* fn_004069bb(const char* s);

// MATCH-ONLY: As in fn_00461000.cpp, _Tidy with throw() keeps the extra
// exception state store out of the cleanup in the narrow money formatter at 0x0075580f.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

typedef std::ostreambuf_iterator<char, std::char_traits<char> > fn_0075580f_Iter;

// MATCH-ONLY: the library's two patterns, as references: the original copies each pattern through
// the pointer the virtual call returns. Safe only because both are expanded in their caller.
struct fn_emit_0075580f_Punct : std::_Mpunct<char>
{
	const pattern& emit() const { return do_neg_format(); }
	const pattern& emit_pos() const { return do_pos_format(); }
};

// MATCH-ONLY: getloc is called by the name 0x00402b73 is claimed under. The linker folded
// grouping, curr_symbol and positive_sign with numpunct's grouping (0x00755f64), falsename
// (0x00405f49) and truename (0x00405f60), which call the same table slots.
// FUNCTION: STARFLEETOP 0x0075580f
template<> fn_0075580f_Iter std::money_put<char, fn_0075580f_Iter>::_Putmfld(
	fn_0075580f_Iter out, bool international, std::ios_base& stream, char fill, bool negative, std::string digits ) const
{
	const std::_Mpunct<char>* punct;
	if ( international )
		punct = &std::use_facet( ((const fn_00402b73_Src&)stream).fn_00402b73(), (std::moneypunct<char, true>*)0, true );
	else
		punct = &std::use_facet( ((const fn_00402b73_Src&)stream).fn_00402b73(), (std::moneypunct<char, false>*)0, true );

	size_t fraction = punct->frac_digits();
	const std::string grouping = ((const std::numpunct<char>*)punct)->grouping();
	if ( fraction < digits.size() && *grouping.c_str() > 0 )
	{
		char separator = punct->thousands_sep();
		const char* rule = grouping.c_str();
		size_t pos = digits.size() - fraction;
		while ( *rule != CHAR_MAX && *rule > 0 && (size_t)*rule < pos )
		{
			pos -= *rule;
			digits.insert( pos, (size_t)1, separator );
			if ( rule[1] > 0 )
				++rule;
		}
	}

	std::money_base::pattern format;
	std::string sign;
	if ( negative )
	{
		format = ((const fn_emit_0075580f_Punct*)punct)->emit();
		sign = punct->negative_sign();
	}
	else
	{
		format = ((const fn_emit_0075580f_Punct*)punct)->emit_pos();
		sign = ((const std::numpunct<char>*)punct)->truename();
	}
	std::string currency;
	if ( stream.flags() & std::ios_base::showbase )
		currency = ((const std::numpunct<char>*)punct)->falsename();

	bool space = false;
	size_t size = 0;
	size_t field;
	for ( field = 0; field < 4; ++field )
	{
		switch ( format.field[field] )
		{
		case std::money_base::symbol:
			size += currency.size();
			break;
		case std::money_base::sign:
			size += sign.size();
			break;
		case std::money_base::value:
			size += digits.size() + ( fraction > 0 ) +
				( digits.size() <= fraction ? fraction - digits.size() + 1 : 0 );
			break;
		case std::money_base::space:
			space = true;
			break;
		}
	}

	size_t padding = stream.width() <= 0 || (size_t)stream.width() <= size
		? 0 : stream.width() - size;
	std::ios_base::fmtflags adjust = stream.flags() & std::ios_base::adjustfield;
	if ( adjust != std::ios_base::left && ( adjust != std::ios_base::internal || !space ) )
	{
		out = _Rep( out, fill, padding );
		padding = 0;
	}

	for ( field = 0; field < 4; ++field )
	{
		switch ( format.field[field] )
		{
		case std::money_base::symbol:
			out = _Put( out, currency.begin(), currency.size() );
			break;
		case std::money_base::sign:
			if ( 0 < sign.size() )
				out = _Put( out, sign.begin(), 1 );
			break;
		case std::money_base::value:
			if ( !fraction )
				out = _Put( out, digits.begin(), digits.size() );
			else if ( digits.size() <= fraction )
			{
				*out++ = '0';
				*out++ = punct->decimal_point();
				out = _Rep( out, '0', fraction - digits.size() );
				out = _Put( out, digits.begin(), digits.size() );
			}
			else
			{
				out = _Put( out, digits.begin(), digits.size() - fraction );
				*out++ = punct->decimal_point();
				out = _Put( out, digits.end() - fraction, fraction );
			}
			break;
		case std::money_base::space:
			if ( adjust == std::ios_base::internal )
			{
				out = _Rep( out, fill, padding );
				padding = 0;
			}
			break;
		}
	}
	if ( sign.size() > 1 )
		out = _Put( out, sign.begin() + 1, sign.size() - 1 );
	stream.width( 0 );
	return _Rep( out, fill, padding );
}

// MATCH-ONLY: Emit the private monetary formatter at 0x0075580f.
template class std::money_put<char, fn_0075580f_Iter>;

// Defined by the library; declared so that the constructor below calls it.
template<> void std::_Mpunct<char>::_Init(const std::_Locinfo&);

// FUNCTION: STARFLEETOP 0x00755dba
template<> std::_Mpunct<char>::_Mpunct(const std::_Locinfo& info, size_t refs, bool international)
	: std::money_base(refs), _Ifl(international)
{
	_Init(info);
}

// MATCH-ONLY: the specialization of an inline constructor is written only where it is
// called and not expanded.
#pragma inline_depth(0)
std::_Mpunct<char>* fn_emit_00755dba(const std::_Locinfo& info)
{
	return new std::_Mpunct<char>(info, 0, false);
}
#pragma inline_depth()

// HYPOTHESIS: the day and month names, copied for the facet.
// FUNCTION: STARFLEETOP 0x00755dfa
template<> void std::time_get<char, fn_00755e2d_Iter>::_Init(const std::_Locinfo& info)
{
	// MATCH-ONLY: the narrow copy at 0x004069bb is claimed with one parameter, but
	// this caller passes the null type tag as the library's _Maklocstr does.
	_Days = ((char* (*)(const char*, char*))fn_004069bb)(info._Getdays(), (char*)0);
	_Months = ((char* (*)(const char*, char*))fn_004069bb)(info._Getmonths(), (char*)0);
}

// FUNCTION: STARFLEETOP 0x00755e2d
template<> std::ios_base::iostate __cdecl std::time_get<char, fn_00755e2d_Iter>::_Getint(
	fn_00755e2d_Iter& first, fn_00755e2d_Iter& last, int low, int high, int& result )
{
	char text[32];
	char* p = text;
	if ( first != last )
	{
		if ( *first == '+' )
		{
			*p++ = '+';
			++first;
		}
		else if ( *first == '-' )
		{
			*p++ = '-';
			++first;
		}
	}

	bool seen = false;
	while ( first != last && *first == '0' )
	{
		seen = true;
		++first;
	}
	if ( seen )
		*p++ = '0';
	while ( first != last && ( *p = *first ) >= '0' && *p <= '9' )
	{
		if ( p < text + sizeof( text ) - 1 )
			++p;
		seen = true;
		++first;
	}
	if ( !seen )
		p = text;
	*p = 0;

	errno = 0;
	std::ios_base::iostate state = std::ios_base::goodbit;
	char* end;
	long parsed = strtol( text, &end, 10 );
	if ( first == last )
		state |= std::ios_base::eofbit;
	if ( end == text || errno || parsed < low || high < parsed )
		state |= std::ios_base::failbit;
	else
		result = parsed;
	return state;
}

// MATCH-ONLY: VC6 otherwise omits the time field parser at 0x00755e2d.
template class std::time_get<char>;

// FUNCTION: STARFLEETOP 0x00755f64
template<> inline std::string std::numpunct<char>::grouping() const
{
	return do_grouping();
}

// MATCH-ONLY: taking the address makes the compiler write the out-of-line copy of
// numpunct<char>::grouping at 0x00755f64 in this unit.
std::string (std::numpunct<char>::*fn_emit_00755f64())() const
{
	return &std::numpunct<char>::grouping;
}

// FUNCTION: STARFLEETOP 0x00755f7b
template<> std::string std::_Mpunct<char>::negative_sign() const
{
	return do_negative_sign();
}

// MATCH-ONLY: Request just negative_sign at 0x00755f7b. Instantiating the
// whole class emits the library copy of the pattern builder at 0x0075606c.
template std::string std::_Mpunct<char>::negative_sign() const;

// Defined in fn_00756000.cpp (0x0075606c).
template<> void std::_Mpunct<char>::_Makpat(std::money_base::pattern&, char, char, char);

// FUNCTION: STARFLEETOP 0x00755f92
template<> void std::_Mpunct<char>::_Init(const std::_Locinfo& info)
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
