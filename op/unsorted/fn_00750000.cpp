// Unit:      unsorted/fn_00750000.cpp
// Functions: 0x007500cd to 0x00750f39, 34 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow and _Copy of basic_string are called, never emitted here
#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_0055d1a4_string.h"
#include "unsorted/fn_0055d1cb_append.h"
#include "unsorted/fn_0074eff0_num_get.h"
#include <istream>
#include <limits.h>
#include <locale.h>
#include <locale>
#include <new>
#include <ostream>
#include <streambuf>
#include <string.h>
#include <wchar.h>

// The wide _Maklocstr specialization is defined at 0x007535df in fn_00753000.cpp.
namespace std
{
template<> wchar_t* __cdecl _Maklocstr( const char*, wchar_t* );
}

typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0075076e_Iter;

// Defined at 0x0074ef14 in another unit.
template<> fn_0075076e_Iter std::time_put<wchar_t, fn_0075076e_Iter>::do_put( fn_0075076e_Iter, std::ios_base&, const tm*, char, char ) const;

typedef std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_007507c1_Iter;
bool fn_00406487( char ch, const std::locale& loc );

// The library's members that other units define; declared so that this unit calls them.
template<> void std::wstring::_Tidy( bool );
template<> std::wstring& std::wstring::assign( const wchar_t*, size_type );
template<> std::wstring& std::wstring::assign( const std::wstring&, size_type, size_type );
template<> std::wstring& std::wstring::append( size_type, wchar_t );
template<> fn_0075076e_Iter std::money_put<wchar_t, fn_0075076e_Iter>::_Putmfld( fn_0075076e_Iter, bool, std::ios_base&, wchar_t, bool, std::wstring ) const;

// FUNCTION: STARFLEETOP 0x007500cd
template<> fn_0075076e_Iter std::money_put<wchar_t, fn_0075076e_Iter>::do_put( fn_0075076e_Iter out, bool international, std::ios_base& stream, wchar_t fill, const std::wstring& value ) const
{
	// MATCH-ONLY: the library's getloc by the name 0x00402b73 is claimed under.
	const std::ctype<wchar_t>& facet = std::use_facet( ( (const fn_00402b73_Src&)stream ).fn_00402b73(), (const std::ctype<wchar_t>*)0, true );
	const wchar_t* text = value.c_str();
	bool negative = false;
	if ( *text == std::_Widen( '-', (wchar_t*)0 ) )
	{
		negative = true;
		++text;
	}
	size_t count;
	for ( count = 0; facet.is( std::ctype_base::digit, text[count] ); ++count )
		;
	std::wstring digits( text, count );
	if ( count == 0 )
		digits.append( 1, std::_Widen( '0', (wchar_t*)0 ) );
	// MATCH-ONLY: the conversion keeps the result in a temporary first, as the original does.
	return fn_0075076e_Iter( _Putmfld( out, international, stream, fill, negative, digits ) );
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
struct fn_emit_007500cd : std::money_put<wchar_t, fn_0075076e_Iter>
{
	void emit( fn_0075076e_Iter out, std::ios_base& stream, const std::wstring& value );
};

#pragma inline_depth( 0 )
void fn_emit_007500cd::emit( fn_0075076e_Iter out, std::ios_base& stream, const std::wstring& value )
{
	typedef std::money_put<wchar_t, fn_0075076e_Iter> MoneyFacet;
	this->MoneyFacet::do_put( out, false, stream, 0, value );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00750244
template<> std::basic_string<unsigned short> std::_Mpunct<unsigned short>::do_negative_sign() const
{
	return string_type( _Mns );
}

// MATCH-ONLY: inline, so the copy stays a COMDAT like the one other instantiations emit.
// The original folds the char copies onto these two.
// FUNCTION: STARFLEETOP 0x0075027a
template<> inline std::money_base::pattern std::_Mpunct<wchar_t>::do_pos_format() const
{
	return _Mpf;
}

// FUNCTION: STARFLEETOP 0x00750286
template<> inline std::money_base::pattern std::_Mpunct<wchar_t>::do_neg_format() const
{
	return _Mnf;
}

typedef std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > fn_00750487_Iter;

// The token matcher is defined at 0x00753413 in fn_00753000.cpp.
int fn_00753413( fn_00750487_Iter& first, fn_00750487_Iter& last, size_t count, const unsigned short* text );
int fn_0075250a( fn_00750487_Iter& first, fn_00750487_Iter& last, int low, int high, int& value );

// The date parser calls the virtual members themselves, not their public wrappers.

// FUNCTION: STARFLEETOP 0x00750292
template<> fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_time( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	const unsigned short colon = btowc( ':' );
	state |= fn_0075250a( first, last, 0, 23, time->tm_hour );
	if( state != std::ios_base::goodbit || *first != colon )
		state |= std::ios_base::failbit;
	else
		state |= fn_0075250a( ++first, last, 0, 59, time->tm_min );
	if( state != std::ios_base::goodbit || *first != colon )
		state |= std::ios_base::failbit;
	else
		state |= fn_0075250a( ++first, last, 0, 59, time->tm_sec );
	return first;
}

// FUNCTION: STARFLEETOP 0x00750356
template<> fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_date( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base& stream, std::ios_base::iostate& state, tm* time ) const
{
	first = do_get_monthname(first, last, stream, state, time );
	if( state != std::ios_base::goodbit || *first != btowc( ' ' ) )
		state |= std::ios_base::failbit;
	else
		state |= fn_0075250a( ++first, last, 1, 31, time->tm_mday );
	if( state != std::ios_base::goodbit || *first != btowc( ',' ) )
		state |= std::ios_base::failbit;
	else if( ++first == last || *first != btowc( ' ' ) )
		state |= std::ios_base::failbit;
	else
		first = do_get_year(++first, last, stream, state, time );
	if( first == last )
		state |= std::ios_base::eofbit;
	return first;
}

// FUNCTION: STARFLEETOP 0x00750487
template<> fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_weekday( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	int index = fn_00753413( first, last, 0, _Days );
	if( index < 0 )
		state |= std::ios_base::failbit;
	else
		time->tm_wday = index >> 1;
	return first;
}

// FUNCTION: STARFLEETOP 0x007504c5
template<> fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_monthname( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	int index = fn_00753413( first, last, 0, _Months );
	if( index < 0 )
		state |= std::ios_base::failbit;
	else
		time->tm_mon = index >> 1;
	return first;
}

// FUNCTION: STARFLEETOP 0x00750503
template<> fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_year( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	int year;
	state |= fn_0075250a( first, last, 0, 2035, year );
	if( !( state & std::ios_base::failbit ) )
	{
		if( year >= 1900 )
			year -= 1900;
		else if( 135 < year )
			state |= std::ios_base::failbit;
	}
	if( !( state & std::ios_base::failbit ) )
		time->tm_year = year;
	return first;
}

// FUNCTION: STARFLEETOP 0x0075065b
template<> std::messages<wchar_t>::~messages()
{
	delete[] _No;
	delete[] _Yes;
}

// MATCH-ONLY: Make VC6 emit 0x0075065b out of line.
// Constructing the facet makes VC6 emit its unused specialization.
void fn_emit_0075065b( void* storage, const std::_Locinfo& info )
{
	new ( storage ) std::messages<wchar_t>( info );
}

// The deleting destructor and the destructor of moneypunct<wchar_t, true>, both the compiler's own.
// FUNCTION: STARFLEETOP 0x0075067e ??_G?$moneypunct@G$00@std@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x007506b6
template<> std::time_get<wchar_t>::~time_get()
{
	delete[] _Days;
	delete[] _Months;
}

// MATCH-ONLY: Make VC6 emit 0x007506b6 out of line.
// Constructing the facet makes VC6 emit its unused specialization.
void fn_emit_007506b6( void* storage, const std::_Locinfo& info )
{
	new ( storage ) std::time_get<wchar_t>( info );
}

// FUNCTION: STARFLEETOP 0x007506d9 ??1?$moneypunct@G$00@std@@UAE@XZ

// FUNCTION: STARFLEETOP 0x007506de
template<> std::_Mpunct<wchar_t>::~_Mpunct()
{
	delete[] _Mgr;
	delete[] _Mcs;
	delete[] _Mps;
	delete[] _Mns;
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x007506de.
template class std::_Mpunct<wchar_t>;

// FUNCTION: STARFLEETOP 0x0075072e
template<> void std::time_put<wchar_t>::_Init( const std::_Locinfo& info )
{
	_Tnames = info._Gettnames();
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x0075072e.
template class std::time_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > >;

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

// FUNCTION: STARFLEETOP 0x00750790
template<> std::wstreambuf::int_type std::wstreambuf::sputc( wchar_t ch )
{
	return pptr() && pptr() < epptr()
		? std::char_traits<wchar_t>::to_int_type( *_Pninc() = ch )
		: overflow( std::char_traits<wchar_t>::to_int_type( ch ) );
}

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized so that VC6 compiles it here, as in
// unsorted/fn_004055d4_do_get.h. The original's compiler had compiled it before _Getifld, so it knew
// that _Tidy cannot throw and set no unwind state before the two string destructors of _Getifld.
template<> inline void std::string::_Tidy( bool _Built )
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// FUNCTION: STARFLEETOP 0x007507c1
template<> int __cdecl std::num_get<wchar_t, fn_007507c1_Iter>::_Getifld( char* text,
	fn_007507c1_Iter& first, fn_007507c1_Iter& last, std::ios_base::fmtflags flags,
	const std::locale& loc )
{
	wchar_t zero = btowc( '0' );
	const std::numpunct<wchar_t>& punct =
		std::use_facet( loc, (std::numpunct<wchar_t>*)0, true );
	const std::string grouping = punct.grouping();
	wchar_t separator = punct.thousands_sep();
	char* p = text;
	if ( first != last )
	{
		if ( *first == btowc( '+' ) )
		{
			*p++ = '+';
			++first;
		}
		else if ( *first == btowc( '-' ) )
		{
			*p++ = '-';
			++first;
		}
	}

	std::ios_base::fmtflags field = flags & std::ios_base::basefield;
	int radix = field == std::ios_base::oct ? 8 : field == std::ios_base::hex ? 16 :
		field == 0 ? 0 : 10;
	bool seen = false;
	bool nonzero = false;
	if ( first != last && *first == zero )
	{
		seen = true;
		++first;
		if ( first != last && ( *first == btowc( 'x' ) || *first == btowc( 'X' ) ) &&
			( !radix || radix == 16 ) )
		{
			radix = 16;
			seen = false;
			++first;
		}
		else if ( !radix )
			radix = 8;
	}

	int symbols = !radix || radix == 10 ? 10 : radix == 8 ? 8 : 22;
	std::string groups( (size_t)1, (char)( seen != 0 ) );
	size_t group = 0;
	for ( char* const stop = text + 31; first != last; ++first )
	{
		if ( memchr( "0123456789abcdefABCDEF", *p = (char)wctob( *first ), symbols ) )
		{
			if ( ( nonzero || *p != '0' ) && p < stop )
			{
				++p;
				nonzero = true;
			}
			seen = true;
			if ( groups[group] != CHAR_MAX )
				++groups[group];
		}
		else if ( !groups[group] || !separator || *first != separator )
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
			seen = false;
	}
	const char* rule = grouping.c_str();
	for ( ; seen && group > 0; --group )
	{
		if ( *rule == CHAR_MAX )
			break;
		if ( ( --group > 0 && *rule != groups[group] ) ||
			( group == 0 && *rule < groups[group] ) )
			seen = false;
		else if ( rule[1] > 0 )
			++rule;
	}
	if ( seen && !nonzero )
		*p++ = '0';
	else if ( !seen )
		p = text;
	*p = 0;
	return radix;
}

// FUNCTION: STARFLEETOP 0x00750b90
template<> int __cdecl std::num_get<wchar_t, fn_007507c1_Iter>::_Getffld( char* text,
	fn_007507c1_Iter& first, fn_007507c1_Iter& last, const std::locale& loc )
{
	wchar_t zero = btowc( '0' );
	const std::numpunct<wchar_t>& punct =
		std::use_facet( loc, (std::numpunct<wchar_t>*)0, true );
	char* p = text;
	if ( first != last )
	{
		if ( *first == btowc( '+' ) )
		{
			*p++ = '+';
			++first;
		}
		else if ( *first == btowc( '-' ) )
		{
			*p++ = '-';
			++first;
		}
	}

	bool seen = false;
	for ( ; first != last && *first == zero; ++first )
		seen = true;
	if ( seen )
		*p++ = '0';

	int digits = 0;
	int power = 0;
	for ( ; first != last && fn_00406487( *p = (char)wctob( *first ), loc ); seen = true, ++first )
	{
		if ( digits < 36 )
		{
			++p;
			++digits;
		}
		else
			++power;
	}

	if ( first != last && *first == punct.decimal_point() )
	{
		*p++ = localeconv()->decimal_point[0];
		++first;
	}
	if ( !digits )
	{
		for ( ; first != last && *first == zero; ++first )
		{
			--power;
			seen = true;
		}
		if ( power < 0 )
		{
			*p++ = '0';
			++power;
		}
	}
	for ( ; first != last && fn_00406487( *p = (char)wctob( *first ), loc ); seen = true, ++first )
	{
		if ( digits < 36 )
		{
			++p;
			++digits;
		}
	}

	if ( seen && first != last && ( *first == btowc( 'e' ) || *first == btowc( 'E' ) ) )
	{
		*p++ = 'e';
		++first;
		seen = false;
		digits = 0;
		if ( first != last )
		{
			if ( *first == btowc( '+' ) )
			{
				*p++ = '+';
				++first;
			}
			else if ( *first == btowc( '-' ) )
			{
				*p++ = '-';
				++first;
			}
		}
		for ( ; first != last && *first == zero; ++first )
			seen = true;
		if ( seen )
			*p++ = '0';
		for ( ; first != last && fn_00406487( *p = (char)wctob( *first ), loc ); seen = true, ++first )
		{
			if ( digits < 8 )
			{
				++p;
				++digits;
			}
		}
	}
	if ( !seen )
		p = text;
	*p = 0;
	return power;
}

// MATCH-ONLY: A full num_get specialization emits the bool overload and
// competing wide append definitions. Request only the two parsers below.
struct fn_emit_007507c1 : std::num_get<wchar_t, fn_007507c1_Iter>
{
	void emit( fn_007507c1_Iter first, fn_007507c1_Iter last, std::ios_base& stream,
		std::ios_base::iostate& state, double& number, long& integer );
};

#pragma inline_depth( 0 )
void fn_emit_007507c1::emit( fn_007507c1_Iter first, fn_007507c1_Iter last, std::ios_base& stream,
	std::ios_base::iostate& state, double& number, long& integer )
{
	typedef std::num_get<wchar_t, fn_007507c1_Iter> InputFacet;
	this->InputFacet::do_get( first, last, stream, state, number );
	this->InputFacet::do_get( first, last, stream, state, integer );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00750edb
template<> char* std::num_put<wchar_t, fn_0075076e_Iter>::_Ffmt( char* buffer, char length, std::ios_base::fmtflags flags )
{
	char* p = buffer;
	*p++ = '%';
	if ( flags & std::ios_base::showpos )
		*p++ = '+';
	if ( flags & std::ios_base::showpoint )
		*p++ = '#';
	*p++ = '.';
	*p++ = '*';
	if ( length )
		*p++ = length;
	std::ios_base::fmtflags notation = flags & std::ios_base::floatfield;
	*p++ = notation == std::ios_base::fixed ? 'f' : notation == std::ios_base::scientific ? 'e' : 'g';
	*p = 0;
	return buffer;
}

// MATCH-ONLY: _Fput expands the output loops but calls iterator assignment at 0x0075076e.
#pragma inline_depth( 1 )
// FUNCTION: STARFLEETOP 0x00750f39
template<> fn_0075076e_Iter __cdecl std::num_put<wchar_t, fn_0075076e_Iter>::_Fput(
	fn_0075076e_Iter out, std::ios_base& stream, wchar_t fill, const char* text, size_t zeroes, size_t size )
{
	size_t width = stream.width() <= 0 || (size_t)stream.width() <= zeroes + size
		? 0 : stream.width() - zeroes - size;
	std::ios_base::fmtflags adjust = stream.flags() & std::ios_base::adjustfield;
	if ( adjust != std::ios_base::left && adjust != std::ios_base::internal )
	{
		out = _Rep( out, fill, width );
		width = 0;
	}
	else if ( adjust == std::ios_base::internal )
	{
		if ( size > 0 && ( *text == '+' || *text == '-' ) )
		{
			out = _Putc( out, text, 1 );
			++text;
			--size;
		}
		out = _Rep( out, fill, width );
		width = 0;
	}

	const char* point = (const char*)memchr( text, localeconv()->decimal_point[0], size );
	if ( point )
	{
		const std::numpunct<wchar_t>& punct =
			std::use_facet( stream.getloc(), (std::numpunct<wchar_t>*)0, true );
		size_t span = point - text + 1;
		out = _Putc( out, text, span - 1 );
		*out++ = punct.decimal_point();
		text += span;
		size -= span;
	}
	const char* exponent = (const char*)memchr( text, 'e', size );
	if ( exponent )
	{
		size_t span = exponent - text + 1;
		out = _Putc( out, text, span - 1 );
		out = _Rep( out, btowc( '0' ), zeroes );
		zeroes = 0;
		out = _Putc( out, stream.flags() & std::ios_base::uppercase ? "E" : "e", 1 );
		text += span;
		size -= span;
	}
	out = _Putc( out, text, size );
	out = _Rep( out, btowc( '0' ), zeroes );
	stream.width( 0 );
	return _Rep( out, fill, width );
}

#pragma inline_depth()

// MATCH-ONLY: Access the two protected numeric helpers without instantiating
// unrelated overloads that emit a second wide string append at 0x0055d1cb.
struct fn_emit_00750edb : std::num_put<wchar_t, fn_0075076e_Iter>
{
	static void emitFormat( char* buffer );
	static void emitField( fn_0075076e_Iter out, std::ios_base& stream, const char* text );
};

#pragma inline_depth( 0 )
void fn_emit_00750edb::emitFormat( char* buffer )
{
	_Ffmt( buffer, 0, 0 );
}

void fn_emit_00750edb::emitField( fn_0075076e_Iter out, std::ios_base& stream, const char* text )
{
	_Fput( out, stream, 0, text, 0, 1 );
}
#pragma inline_depth()

// MATCH-ONLY: constructing the facet emits its vftable, and so 0x0075067e and 0x007506d9.
void fn_emit_0075067e( void* storage )
{
	new ( storage ) std::moneypunct<wchar_t, true>;
}
