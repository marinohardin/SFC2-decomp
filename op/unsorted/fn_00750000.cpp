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

// FUNCTION: STARFLEETOP 0x00750209
template<> inline unsigned short std::numpunct<unsigned short>::do_decimal_point() const
{
	return _Dp;
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
struct fn_emit_00750209 : std::numpunct<unsigned short>
{
	unsigned short emit() const;
};

#pragma inline_depth( 0 )
unsigned short fn_emit_00750209::emit() const
{
	typedef std::numpunct<unsigned short> tFacet;
	return this->tFacet::do_decimal_point();
}
#pragma inline_depth()

// MATCH-ONLY: declared here so that the string's _Tidy is called, as the original does; defined below.
template<> inline void std::string::_Tidy( bool _Built ) throw();

// FUNCTION: STARFLEETOP 0x0075020e
template<> std::string std::numpunct<char>::do_grouping() const
{
	return string_type( _Gr );
}

// MATCH-ONLY: VC6 emits the specialization above only where it is called.
struct fn_emit_0075020e : std::numpunct<char>
{
	std::string emit() const;
};

#pragma inline_depth( 0 )
std::string fn_emit_0075020e::emit() const
{
	typedef std::numpunct<char> tFacet;
	return this->tFacet::do_grouping();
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

#include "unsorted/fn_00750292_time_get.h"	// 0x00750292 to 0x00750503

// FUNCTION: STARFLEETOP 0x00750585
template<> std::ctype<wchar_t>::~ctype()
{
	if( _Ctype._Delfl )
		free( (void*)_Ctype._Table );
}

// FUNCTION: STARFLEETOP 0x007505c1
template<> inline std::time_put<wchar_t>::~time_put()
{
}

// MATCH-ONLY: VC6 emits the destructor above only where it is called.
#pragma inline_depth( 0 )
void fn_emit_007505c1( std::time_put<wchar_t>* facet )
{
	typedef std::time_put<wchar_t> tFacet;
	facet->tFacet::~tFacet();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x007505f7
// FUNCTION: STARFLEETOP 0x00750613
template<> std::numpunct<wchar_t>::~numpunct()
{
	delete[] _Gr;
	delete[] _Nf;
	delete[] _Nt;
}

// MATCH-ONLY: Constructing the facet makes VC6 emit its vftable and deleting destructor.
void fn_emit_00750613( void* storage, const std::_Locinfo& info )
{
	new ( storage ) std::numpunct<wchar_t>( info );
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

// MATCH-ONLY: emit the member at 0x0075072e alone. Instantiating the facet would emit a do_put that
// differs from 0x0074ef14, by the _Tidy this unit specializes for _Getifld.
struct fn_emit_0075072e : std::time_put<wchar_t>
{
	void emit( const std::_Locinfo& info );
};

#pragma inline_depth( 0 )
void fn_emit_0075072e::emit( const std::_Locinfo& info )
{
	_Init( info );
}
#pragma inline_depth()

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

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw(), as in unsorted/fn_00751000.cpp.
// The original's compiler had compiled it before _Getifld, so it knew that _Tidy cannot throw and set
// no unwind state before the two string destructors of _Getifld.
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

// FUNCTION: STARFLEETOP 0x007507c1
int __cdecl std::num_get<wchar_t, fn_007507c1_Iter>::_Getifld( char* text,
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
int __cdecl std::num_get<wchar_t, fn_007507c1_Iter>::_Getffld( char* text,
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

// FUNCTION: STARFLEETOP 0x00750edb
inline char* std::num_put<wchar_t, fn_0075076e_Iter>::_Ffmt( char* buffer, char length, std::ios_base::fmtflags flags )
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
fn_0075076e_Iter __cdecl std::num_put<wchar_t, fn_0075076e_Iter>::_Fput(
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

// MATCH-ONLY: constructing the facet emits its vftable, and so 0x0075067e and 0x007506d9.
void fn_emit_0075067e( void* storage )
{
	new ( storage ) std::moneypunct<wchar_t, true>;
}

#include "unsorted/fn_0074eedb_narrow.h"
#include "unsorted/fn_007514e3_init.h"

// MATCH-ONLY: makes VC6 emit _Ffmt, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
struct fn_emit_00750edb : std::num_put<wchar_t, fn_0075076e_Iter> { static char* use( char* buffer, std::ios_base::fmtflags flags ) { return _Ffmt( buffer, 0, flags ); } };
char* fn_emit_00750edb_use( char* buffer, std::ios_base::fmtflags flags ) { return fn_emit_00750edb::use( buffer, flags ); }
#pragma inline_depth()
