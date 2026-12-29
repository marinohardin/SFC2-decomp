// Unit:      unsorted/fn_00751000.cpp
// Functions: 0x0075121e to 0x00751e16, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0055d1a4_string.h"
#include <limits.h>
// MATCH-ONLY: Use the same append specialization as fn_0055D000.cpp
// at 0x0055d1cb for the money facet overloads.
template<> inline std::wstring& std::wstring::append( size_type _M, wchar_t _C )
{
	if( (size_type)-1 - _Len <= _M )	// MATCH-ONLY: npos, which VC6 reads from memory in a specialization
		_Xlen();
	size_type _N;
	if( 0 < _M && _Grow( _N = _Len + _M ) )
	{
		std::char_traits<wchar_t>::assign( _Ptr + _Len, _M, _C );
		_Eos( _N );
	}
	return (*this);
}

#include <locale>
#include <ostream>
#include <wchar.h>



// MATCH-ONLY: As in fn_00461000.cpp, _Tidy with throw() keeps the extra
// exception state store out of the cleanup of the grouping string in _Putmfld at 0x00751e16.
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

typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0075121e_Iter;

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

// FUNCTION: STARFLEETOP 0x00751e16
template<> fn_0075121e_Iter std::money_put<wchar_t, fn_0075121e_Iter>::_Putmfld(
	fn_0075121e_Iter out, bool international, std::ios_base& stream, wchar_t fill, bool negative, std::wstring digits ) const
{
	const std::_Mpunct<wchar_t>* punct;
	if ( international )
		punct = &std::use_facet( stream.getloc(), (std::moneypunct<wchar_t, true>*)0, true );
	else
		punct = &std::use_facet( stream.getloc(), (std::moneypunct<wchar_t, false>*)0, true );

	size_t fraction = punct->frac_digits();
	const std::string grouping = punct->grouping();
	if ( fraction < digits.size() && *grouping.c_str() > 0 )
	{
		wchar_t separator = punct->thousands_sep();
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
	std::wstring sign;
	if ( negative )
	{
		format = punct->neg_format();
		sign = punct->negative_sign();
	}
	else
	{
		format = punct->pos_format();
		sign = punct->positive_sign();
	}
	std::wstring currency;
	if ( stream.flags() & std::ios_base::showbase )
		currency = punct->curr_symbol();

	bool space = false;
	size_t size = 0;
	for ( size_t i = 0; i < 4; ++i )
	{
		switch ( format.field[i] )
		{
		case std::money_base::space:
			space = true;
			break;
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

	for ( size_t field = 0; field < 4; ++field )
	{
		switch ( format.field[field] )
		{
		case std::money_base::space:
			if ( adjust == std::ios_base::internal )
			{
				out = _Rep( out, fill, padding );
				padding = 0;
			}
			break;
		case std::money_base::symbol:
			out = _Put( out, currency.begin(), currency.size() );
			break;
		case std::money_base::sign:
			if ( sign.size() )
				out = _Put( out, sign.begin(), 1 );
			break;
		case std::money_base::value:
			if ( !fraction )
				out = _Put( out, digits.begin(), digits.size() );
			else if ( digits.size() <= fraction )
			{
				*out++ = btowc( '0' );
				*out++ = punct->decimal_point();
				out = _Rep( out, btowc( '0' ), fraction - digits.size() );
				out = _Put( out, digits.begin(), digits.size() );
			}
			else
			{
				out = _Put( out, digits.begin(), digits.size() - fraction );
				*out++ = punct->decimal_point();
				out = _Put( out, digits.end() - fraction, fraction );
			}
			break;
		}
	}
	if ( sign.size() > 1 )
		out = _Put( out, sign.begin() + 1, sign.size() - 1 );
	stream.width( 0 );
	return _Rep( out, fill, padding );
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x00751e16.
template class std::money_put<wchar_t, fn_0075121e_Iter>;
