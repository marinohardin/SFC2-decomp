// Unit:      unsorted/fn_00751000.cpp
// Functions: 0x0075121e to 0x00751e16, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow and _Copy of basic_string are called, never emitted here
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_0055d1a4_string.h"
#include <istream>
#include <limits.h>
#include <locale>
#include <ostream>
#include <string.h>
#include <wchar.h>

// The wide _Maklocstr specialization is defined at 0x007535df in fn_00753000.cpp.
namespace std
{
template<> wchar_t* __cdecl _Maklocstr( const char*, wchar_t* );

// The international wide money facet is defined at 0x007530a4.
template<> const moneypunct<wchar_t, true>& use_facet(
	const locale&, const moneypunct<wchar_t, true>*, bool );
}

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

typedef std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_00751568_Iter;

// Defined at 0x0074fdda, 0x0074ff0f, 0x0074ff99 and 0x007500cd in other units.
template<> fn_00751568_Iter std::money_get<wchar_t, fn_00751568_Iter>::do_get( fn_00751568_Iter, fn_00751568_Iter, bool, std::ios_base&, std::ios_base::iostate&, long double& ) const;
template<> fn_00751568_Iter std::money_get<wchar_t, fn_00751568_Iter>::do_get( fn_00751568_Iter, fn_00751568_Iter, bool, std::ios_base&, std::ios_base::iostate&, std::wstring& ) const;
template<> fn_0075121e_Iter std::money_put<wchar_t, fn_0075121e_Iter>::do_put( fn_0075121e_Iter, bool, std::ios_base&, wchar_t, long double ) const;
template<> fn_0075121e_Iter std::money_put<wchar_t, fn_0075121e_Iter>::do_put( fn_0075121e_Iter, bool, std::ios_base&, wchar_t, const std::wstring& ) const;
char* fn_004069bb( const char* s );

// MATCH-ONLY: the linker folded the money facet's positive_sign and curr_symbol with numpunct<char>'s
// truename (0x00405f60) and falsename (0x00405f49), which call the same table slots, so they are called
// by those names; the cast keeps the wide string the call returns.
template<> std::string std::numpunct<char>::falsename() const;
template<> std::string std::numpunct<char>::truename() const;
typedef std::wstring (std::numpunct<char>::*fn_00751568_Text)() const;
#define fn_00751568_positive_sign( punct ) \
	( ( (const std::numpunct<char>*)( punct ) )->*(fn_00751568_Text)&std::numpunct<char>::truename )()
#define fn_00751568_curr_symbol( punct ) \
	( ( (const std::numpunct<char>*)( punct ) )->*(fn_00751568_Text)&std::numpunct<char>::falsename )()

// MATCH-ONLY: a wide string that numpunct<char>'s falsename builds in place. VC6 copies the result of a
// call through a member pointer, so here the address the result goes to is passed as the argument it is.
struct fn_00751568_CurrSymbol
{
	typedef std::wstring Text;
	typedef void (std::numpunct<char>::*Call)( void* ) const;
	fn_00751568_CurrSymbol( const void* punct )
	{
		( (const std::numpunct<char>*)punct->*(Call)&std::numpunct<char>::falsename )( this );
	}
	~fn_00751568_CurrSymbol()
	{
		( (Text*)this )->Text::~Text();
	}
	void* m_text[sizeof( Text ) / sizeof( void* )];
};

// MATCH-ONLY: _Iput expands the output loops but calls iterator assignment at 0x0075076e.
// getloc is called by the name 0x00402b73 is claimed under.
#pragma inline_depth( 1 )
// FUNCTION: STARFLEETOP 0x0075121e
template<> fn_0075121e_Iter __cdecl std::num_put<wchar_t, fn_0075121e_Iter>::_Iput(
	fn_0075121e_Iter out, std::ios_base& stream, wchar_t fill, char* text, size_t size )
{
	size_t prefix = *text == '+' || *text == '-' ? 1
		: *text == '0' && ( text[1] == 'x' || text[1] == 'X' ) ? 2
		: 0;
	const std::numpunct<wchar_t>& punct = std::use_facet(
		( (const fn_00402b73_Src&)stream ).fn_00402b73(), (std::numpunct<wchar_t>*)0, true );
	const std::string grouping = punct.grouping();
	const wchar_t separator = punct.thousands_sep();
	bool grouped = *grouping.c_str() > 0;
	if ( grouped )
	{
		const char* rule = grouping.c_str();
		size_t pos = size;
		for ( grouped = false; *rule != CHAR_MAX && *rule > 0 && (size_t)*rule < pos - prefix; grouped = true )
		{
			pos -= *rule;
			memmove( &text[pos + 1], &text[pos], size + 1 - pos );
			text[pos] = ',';
			++size;
			if ( rule[1] > 0 )
				++rule;
		}
	}

	size_t padding = stream.width() <= 0 || (size_t)stream.width() <= size
		? 0 : stream.width() - size;
	std::ios_base::fmtflags adjust = stream.flags() & std::ios_base::adjustfield;
	if ( adjust != std::ios_base::left && adjust != std::ios_base::internal )
	{
		out = _Rep( out, fill, padding );
		padding = 0;
	}
	else if ( adjust == std::ios_base::internal )
	{
		out = _Putc( out, text, prefix );
		text += prefix;
		size -= prefix;
		out = _Rep( out, fill, padding );
		padding = 0;
	}

	if ( !grouped )
		out = _Putc( out, text, size );
	else
		for ( ; ; ++text, --size )
		{
			size_t span = strcspn( text, "," );
			out = _Putc( out, text, span );
			text += span;
			size -= span;
			if ( size == 0 )
				break;
			if ( separator != (wchar_t)0 )
				out = _Rep( out, separator, 1 );
		}
	stream.width( 0 );
	return _Rep( out, fill, padding );
}
#pragma inline_depth()

// MATCH-ONLY: a derived class reaches the protected member, so this unit emits it.
struct fn_emit_0075121e : std::num_put<wchar_t, fn_0075121e_Iter>
{
	static void emit( fn_0075121e_Iter out, std::ios_base& stream, char* text );
};

#pragma inline_depth( 0 )
void fn_emit_0075121e::emit( fn_0075121e_Iter out, std::ios_base& stream, char* text )
{
	_Iput( out, stream, 0, text, 1 );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x007514cc
template<> std::wstring std::numpunct<wchar_t>::truename() const
{
	return do_truename();
}

// MATCH-ONLY: the narrow copy at 0x004069bb is claimed with one parameter, but
// this caller passes the null type tag as the library's _Maklocstr does.
// FUNCTION: STARFLEETOP 0x007514e3
template<> void std::numpunct<wchar_t>::_Init( const std::_Locinfo& info )
{
	const lconv* conventions = info._Getlconv();
	_Dp = btowc( conventions->decimal_point[0] );
	_Ks = btowc( conventions->thousands_sep[0] );
	_Gr = ((char* (*)( const char*, char* ))fn_004069bb)( conventions->grouping, (char*)0 );
	_Nf = std::_Maklocstr( info._Getfalse(), (wchar_t*)0 );
	_Nt = std::_Maklocstr( info._Gettrue(), (wchar_t*)0 );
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

// MATCH-ONLY: the library's neg_format, as a reference: the original copies the pattern through
// the pointer the virtual call returns. Safe only because emit is expanded in its caller.
struct fn_emit_00751568_Punct : std::_Mpunct<wchar_t>
{
	const pattern& emit() const { return do_neg_format(); }
	const pattern& emit_pos() const { return do_pos_format(); }
};

// MATCH-ONLY: getloc and grouping are called by the names 0x00402b73 and 0x00755f64 are claimed
// under; the linker folded the money facet's grouping with numpunct<char>'s.
// FUNCTION: STARFLEETOP 0x00751568
template<> std::wstring std::money_get<wchar_t, fn_00751568_Iter>::_Getmfld(
	fn_00751568_Iter& first, fn_00751568_Iter& last, bool international, std::ios_base& stream ) const
{
	const std::_Mpunct<wchar_t>* punct;
	if ( international )
		punct = &std::use_facet( ( (const fn_00402b73_Src&)stream ).fn_00402b73(), (std::moneypunct<wchar_t, true>*)0, true );
	else
		punct = &std::use_facet( ( (const fn_00402b73_Src&)stream ).fn_00402b73(), (std::moneypunct<wchar_t, false>*)0, true );
	const std::ctype<wchar_t>& type =
		std::use_facet( ( (const fn_00402b73_Src&)stream ).fn_00402b73(), (std::ctype<wchar_t>*)0, true );

	bool failed = false;
	bool negative = false;
	std::wstring sign;
	std::wstring digits;
	std::money_base::pattern format;
	format = ((const fn_emit_00751568_Punct*)punct)->emit();
	for ( size_t field = 0; !failed && field < 4; ++field )
	{
		switch ( format.field[field] )
		{
		case std::money_base::symbol:
			{
				fn_00751568_CurrSymbol symbolText( punct );
				std::wstring& currency = *(std::wstring*)&symbolText;
				if ( !( stream.flags() & std::ios_base::showbase ) &&
					( ( field == 3 && sign.empty() ) || first == last ||
					  *first != *currency.c_str() ) )
					currency.erase();
				const wchar_t* symbol = currency.begin();
				while ( first != last && symbol != currency.end() && *first == *symbol )
				{
					++symbol;
					++first;
				}
				if ( symbol != currency.end() )
					failed = true;
			}
			break;
		case std::money_base::sign:
			if ( first != last )
			{
				if ( 0 < fn_00751568_positive_sign( punct ).size() && fn_00751568_positive_sign( punct )[0] == *first )
				{
					++first;
					sign = fn_00751568_positive_sign( punct );
				}
				else if ( 0 < punct->negative_sign().size() && punct->negative_sign()[0] == *first )
				{
					++first;
					sign = punct->negative_sign(), negative = true;
				}
			}
			if ( sign.size() == 1 )
				sign.erase();
			break;
		case std::money_base::value:
			{
				int decimals = 0;
				int fraction = punct->frac_digits();
				const std::string grouping = ( (const std::numpunct<char>*)punct )->grouping();
				if ( *grouping.c_str() <= 0 )
				{
					while ( first != last && type.is( std::ctype_base::digit, *first ) )
						digits.append( (size_t)1, *first++ );
				}
				else
				{
					wchar_t separator = punct->thousands_sep();
					std::string groups( (size_t)1, (char)0 );
					size_t group = 0;
					for ( ; first != last; ++first )
					{
						if ( type.is( std::ctype_base::digit, *first ) )
						{
							digits.append( (size_t)1, *first );
							if ( groups[group] != CHAR_MAX )
								++groups[group];
						}
						else if ( !groups[group] || *first != separator )
							break;
						else
						{
							groups.append( (size_t)1, (char)0 );
							++group;
						}
					}
					if ( group )
					{
						if ( groups[group] > 0 )
							++group;
						else
							failed = true;
					}
					const char* rule = grouping.c_str();
					for ( ; !failed && group > 0; --group )
					{
						if ( *rule == CHAR_MAX )
							break;
						if ( ( --group > 0 && *rule != groups[group] ) ||
							( !group && *rule < groups[group] ) )
							failed = true;
						else if ( rule[1] > 0 )
							++rule;
					}
					if ( failed )
						break;
				}

				if ( first != last && *first == punct->decimal_point() )
				{
					++first;
					for ( ; first != last && type.is( std::ctype_base::digit, *first ); ++first )
					{
						if ( decimals < fraction )
						{
							digits.append( (size_t)1, *first );
							++decimals;
						}
					}
				}
				if ( digits.empty() )
					failed = true;
				else
					for ( ; decimals < fraction; ++decimals )
						digits.append( (size_t)1, btowc( '0' ) );
			}
			break;
		default:
			if ( field != 3 )
				while ( first != last && type.is( std::ctype_base::space, *first ) )
					++first;
			break;
		}
	}

	if ( !failed && 0 < sign.size() )
	{
		const wchar_t* suffix = sign.begin();
		while ( first != last && ++suffix != sign.end() && *first == *suffix )
			++first;
		if ( suffix != sign.end() )
			failed = true;
	}

	if ( failed )
		digits.erase();
	else if ( negative )
		digits.insert( (size_t)0, (size_t)1, btowc( '-' ) );
	return digits;
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x00751568.
template class std::money_get<wchar_t, fn_00751568_Iter>;

// MATCH-ONLY: getloc, grouping and the two patterns are reached as in 0x00751568 above.
// FUNCTION: STARFLEETOP 0x00751e16
template<> fn_0075121e_Iter std::money_put<wchar_t, fn_0075121e_Iter>::_Putmfld(
	fn_0075121e_Iter out, bool international, std::ios_base& stream, wchar_t fill, bool negative, std::wstring digits ) const
{
	const std::_Mpunct<wchar_t>* punct;
	if ( international )
		punct = &std::use_facet( ( (const fn_00402b73_Src&)stream ).fn_00402b73(), (std::moneypunct<wchar_t, true>*)0, true );
	else
		punct = &std::use_facet( ( (const fn_00402b73_Src&)stream ).fn_00402b73(), (std::moneypunct<wchar_t, false>*)0, true );

	size_t fraction = punct->frac_digits();
	const std::string grouping = ( (const std::numpunct<char>*)punct )->grouping();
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
		format = ((const fn_emit_00751568_Punct*)punct)->emit();
		sign = punct->negative_sign();
	}
	else
	{
		format = ((const fn_emit_00751568_Punct*)punct)->emit_pos();
		sign = fn_00751568_positive_sign( punct );
	}
	std::wstring currency;
	if ( stream.flags() & std::ios_base::showbase )
		currency = fn_00751568_curr_symbol( punct );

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
			if ( 0 < sign.size() )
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
