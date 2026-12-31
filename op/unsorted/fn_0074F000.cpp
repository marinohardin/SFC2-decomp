// Unit:      unsorted/fn_0074F000.cpp
// Functions: 0x0074f19a to 0x0074ff99, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_APPEND	// MATCH-ONLY: the wide append at 0x0055d1cb is called, never emitted here
#include <errno.h>
#include <limits.h>
#include <locale>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "unsorted/fn_0055d1a4_string.h"
#include "unsorted/fn_0074eff0_num_get.h"

int fn_0074d2ae(unsigned short value);

// The library's members that other units define; declared so that this unit calls them.
template<> void std::wstring::_Tidy( bool );
template<> std::wstring& std::wstring::assign( const std::wstring&, size_type, size_type );
template<> std::wstring& std::wstring::append( size_type, wchar_t );
template<> std::wstring& std::wstring::assign( const wchar_t*, size_type );
template<> void std::wstring::resize( size_type );
template<> std::wstring std::numpunct<wchar_t>::truename() const;
template<> fn_0074f786_Iter& std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> >::operator=( wchar_t );
namespace std
{
template<> wchar_t* __cdecl _Maklocstr( const char*, wchar_t* );
template<> const numpunct<wchar_t>& use_facet( const locale&, const numpunct<wchar_t>*, bool );
}

// FUNCTION: STARFLEETOP 0x0074f19a
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, unsigned short& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	int base = _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) );
	char* digits = text[0] == '-' ? text + 1 : text;
	const unsigned long number = strtoul( digits, &end, base );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == digits || errno != 0 || USHRT_MAX < number )
		state |= std::ios_base::failbit;
	else
		value = (unsigned short)( text[0] == '-' ? 0 - number : number );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f266
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, unsigned int& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	int base = _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) );
	char* digits = text[0] == '-' ? text + 1 : text;
	const unsigned long number = strtoul( digits, &end, base );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == digits || errno != 0 || UINT_MAX < number )
		state |= std::ios_base::failbit;
	else
		value = (unsigned int)( text[0] == '-' ? 0 - number : number );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f32e
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, long& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	const long number = strtol( text, &end, _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f3dc
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, unsigned long& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	const unsigned long number = strtoul( text, &end, _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f48a
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, float& value ) const
{
	char text[76];
	char* end;
	errno = 0;
	float number = _Stof( text, &end, _Getffld( text, first, last, fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f534
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, double& value ) const
{
	char text[76];
	char* end;
	errno = 0;
	double number = _Stod( text, &end, _Getffld( text, first, last, fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f5de
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, long double& value ) const
{
	char text[76];
	char* end;
	errno = 0;
	long double number = _Stold( text, &end, _Getffld( text, first, last, fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f688
fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, void*& value ) const
{
	const int wordCount = 1 + ( sizeof( void* ) - 1 ) / sizeof( unsigned long );
	char text[32];
	char* end;
	union
	{
		void* pointer;
		unsigned long words[wordCount];
	} number;
	for( int index = 0; ; ++first )
	{
		errno = 0;
		number.words[index] = strtoul( text, &end, _Getifld( text, first, last, std::ios_base::hex, fn_0074eff0_getloc( stream ) ) );
		if( first == last )
			state |= std::ios_base::eofbit;
		if( end == text || errno != 0 )
		{
			state |= std::ios_base::failbit;
			break;
		}
		if( wordCount <= ++index )
			break;
		if( first == last || *first != btowc( ':' ) )
		{
			state |= std::ios_base::failbit;
			break;
		}
	}
	if( !( state & std::ios_base::failbit ) )
		value = number.pointer;
	return first;
}

// MATCH-ONLY: VC6 emits the eight specializations above only where they are called; the facet's own
// table would bring its other members too.
struct fn_emit_0074f19a : std::num_get<wchar_t, fn_0074eff0_Iter>
{
	void emit( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream,
		std::ios_base::iostate& state, unsigned short& shortValue, unsigned int& intValue,
		long& longValue, unsigned long& unsignedLongValue, float& floatValue,
		double& doubleValue, long double& longDoubleValue, void*& pointerValue );
};

#pragma inline_depth( 0 )
void fn_emit_0074f19a::emit( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream,
	std::ios_base::iostate& state, unsigned short& shortValue, unsigned int& intValue,
	long& longValue, unsigned long& unsignedLongValue, float& floatValue,
	double& doubleValue, long double& longDoubleValue, void*& pointerValue )
{
	typedef std::num_get<wchar_t, fn_0074eff0_Iter> InputFacet;
	this->InputFacet::do_get( first, last, stream, state, shortValue );
	this->InputFacet::do_get( first, last, stream, state, intValue );
	this->InputFacet::do_get( first, last, stream, state, longValue );
	this->InputFacet::do_get( first, last, stream, state, unsignedLongValue );
	this->InputFacet::do_get( first, last, stream, state, floatValue );
	this->InputFacet::do_get( first, last, stream, state, doubleValue );
	this->InputFacet::do_get( first, last, stream, state, longDoubleValue );
	this->InputFacet::do_get( first, last, stream, state, pointerValue );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0074f786
fn_0074f786_Iter std::num_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, std::ios_base& stream, wchar_t fill, bool value ) const
{
	const std::numpunct<wchar_t>& punct = std::use_facet( fn_0074eff0_getloc( stream ), (const std::numpunct<wchar_t>*)0, true );
	std::wstring text;
	if( !( stream.flags() & std::ios_base::boolalpha ) )
		text.append( 1, btowc( value ? '1' : '0' ) );
	else if( value )
		text = punct.truename();
	else
		text = fn_00405f49_falsename( punct );
	size_t padding = stream.width() <= 0 || (size_t)stream.width() <= text.size() ? 0 : stream.width() - text.size();
	std::ios_base::fmtflags adjust = stream.flags() & std::ios_base::adjustfield;
	if( adjust != std::ios_base::left )
	{
		out = _Rep( out, fill, padding );
		padding = 0;
	}
	out = _Put( out, text.c_str(), text.size() );
	stream.width( 0 );
	return _Rep( out, fill, padding );
}

// MATCH-ONLY: the linker folded the wide num_put's _Ifmt with the narrow one (0x0041af43), so it is
// called by that name.
template<> char* std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >::_Ifmt( char*, char, std::ios_base::fmtflags );
struct fn_0074f939_Format : std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> > >
{
	static char* make( char* format, char type, std::ios_base::fmtflags flags )
	{
		return _Ifmt( format, type, flags );
	}
};

// FUNCTION: STARFLEETOP 0x0074f939
fn_0074f786_Iter std::num_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, std::ios_base& stream, wchar_t fill, long value ) const
{
	char text[64];
	char format[6];
	// MATCH-ONLY: the conversion keeps the result in a temporary first, as the original does.
	return fn_0074f786_Iter( _Iput( out, stream, fill, text, sprintf( text, fn_0074f939_Format::make( format, 'd', stream.flags() ), value ) ) );
}

// FUNCTION: STARFLEETOP 0x0074f991
fn_0074f786_Iter std::num_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, std::ios_base& stream, wchar_t fill, unsigned long value ) const
{
	char text[64];
	char format[6];
	return fn_0074f786_Iter( _Iput( out, stream, fill, text, sprintf( text, fn_0074f939_Format::make( format, 'u', stream.flags() ), value ) ) );
}

// FUNCTION: STARFLEETOP 0x0074f9e9
fn_0074f786_Iter std::num_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, std::ios_base& stream, wchar_t fill, double value ) const
{
	char text[76];
	char format[8];
	std::streamsize precision = stream.precision() <= 0 && !( stream.flags() & std::ios_base::fixed ) ? 6 : stream.precision();
	int shown = 36 < precision ? 36 : precision;
	return fn_0074f786_Iter( _Fput( out, stream, fill, text, precision - shown,
		sprintf( text, _Ffmt( format, 0, stream.flags() ), shown, value ) ) );
}

// FUNCTION: STARFLEETOP 0x0074fa67
fn_0074f786_Iter std::num_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, std::ios_base& stream, wchar_t fill, long double value ) const
{
	char text[76];
	char format[8];
	std::streamsize precision = stream.precision() <= 0 && !( stream.flags() & std::ios_base::fixed ) ? 6 : stream.precision();
	int shown = 36 < precision ? 36 : precision;
	return fn_0074f786_Iter( _Fput( out, stream, fill, text, precision - shown,
		sprintf( text, _Ffmt( format, 'L', stream.flags() ), shown, value ) ) );
}

// HYPOTHESIS: the frame gives the buffer 65 to 68 bytes; 64 and a terminator is the likeliest.
// FUNCTION: STARFLEETOP 0x0074fae5
fn_0074f786_Iter std::num_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, std::ios_base& stream, wchar_t fill, const void* value ) const
{
	char text[64 + 1];
	const int count = sprintf( text, "%p", value );
	size_t padding = stream.width() <= 0 || stream.width() <= count ? 0 : stream.width() - count;
	std::ios_base::fmtflags adjust = stream.flags() & std::ios_base::adjustfield;
	if( adjust != std::ios_base::left )
	{
		out = _Rep( out, fill, padding );
		padding = 0;
	}
	out = _Putc( out, text, count );
	stream.width( 0 );
	return _Rep( out, fill, padding );
}

// HYPOTHESIS: the separator at +0x0e of the wide numpunct.
// FUNCTION: STARFLEETOP 0x0074fbb7
template<> wchar_t std::numpunct<wchar_t>::do_thousands_sep() const
{
	return _Ks;
}

// MATCH-ONLY: never called; makes VC6 emit 0x0074fbb7, an inline member, in this unit.
class fn_emit_0074fbb7 : public std::numpunct<wchar_t>
{
public:
	typedef std::numpunct<wchar_t> Facet;
	wchar_t emit() const;
	std::wstring emitName() const;
};

#pragma inline_depth(0)
wchar_t fn_emit_0074fbb7::emit() const
{
	return this->Facet::do_thousands_sep();
}

std::wstring fn_emit_0074fbb7::emitName() const
{
	return this->Facet::do_falsename();
}
#pragma inline_depth()

// The library's numpunct<wchar_t>::do_falsename.
// FUNCTION: STARFLEETOP 0x0074fbbc
template<> std::wstring std::numpunct<wchar_t>::do_falsename() const
{
	return std::wstring( _Nf );
}

// FUNCTION: STARFLEETOP 0x0074fbf2
template<> std::wstring std::numpunct<wchar_t>::do_truename() const
{
	return std::wstring( _Nt );
}

// FUNCTION: STARFLEETOP 0x0074fc28
template<> int std::collate<wchar_t>::do_compare( const wchar_t* first1, const wchar_t* last1, const wchar_t* first2, const wchar_t* last2 ) const
{
	return std::_Strcoll( first1, last1, first2, last2, &_Coll );
}

// FUNCTION: STARFLEETOP 0x0074fc6b
template<> std::wstring std::collate<wchar_t>::do_transform( const wchar_t* first, const wchar_t* last ) const
{
	size_t needed;
	size_t count;
	std::wstring text;
	for( count = last - first; ; )
	{
		text.append( count, (wchar_t)0 );
		if( ( needed = std::_Strxfrm( text.begin(), text.end(), first, last, &_Coll ) ) <= text.size() )
			break;
		count = text.size() < needed ? needed - text.size() : 1;
	}
	text.resize( needed );
	return text;
}

// FUNCTION: STARFLEETOP 0x0074fd42
template<> long std::collate<wchar_t>::do_hash( const wchar_t* first, const wchar_t* last ) const
{
	unsigned long value = 0;
	for( ; first != last; ++first )
		value = ( value << 8 | value >> 24 ) + *first;
	return (long)value;
}

// FUNCTION: STARFLEETOP 0x0074fd64
template<> int std::messages<unsigned short>::do_open(const std::string&, const std::locale&) const
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x0074fd69
template<> std::basic_string<unsigned short> std::messages<unsigned short>::do_get( catalog, int, int message, const string_type& fallback ) const
{
	if( message == 0 )
		return string_type( _No );
	if( message == 1 )
		return string_type( _Yes );
	return fallback;
}

// FUNCTION: STARFLEETOP 0x0074fdda
fn_0074eff0_Iter std::money_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, bool international, std::ios_base& stream, std::ios_base::iostate& state, long double& value ) const
{
	std::wstring field = _Getmfld( first, last, international, stream );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( field.size() == 0 )
		state |= std::ios_base::failbit;
	else
	{
		std::string text;
		text.reserve( field.size() );
		for( size_t index = 0; index < field.size(); ++index )
			text += (char)fn_0074d2ae( field[index] );
		const char* begin = text.c_str();
		char* end;
		errno = 0;
		const long double number = _Stold( begin, &end, 0 );
		if( end == begin || errno != 0 )
			state |= std::ios_base::failbit;
		else
			value = number;
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ff0f
fn_0074eff0_Iter std::money_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, bool international, std::ios_base& stream, std::ios_base::iostate& state, std::wstring& value ) const
{
	std::wstring field = _Getmfld( first, last, international, stream );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( field.size() == 0 )
		state |= std::ios_base::failbit;
	else
		value = field;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ff99
fn_0074f786_Iter std::money_put<wchar_t, fn_0074f786_Iter>::do_put( fn_0074f786_Iter out, bool international, std::ios_base& stream, wchar_t fill, long double value ) const
{
	bool negative = false;
	if( value < 0 )
	{
		negative = true;
		value = -value;
	}
	size_t exponent;
	for( exponent = 0; 1e35 <= value && exponent < 5000; exponent += 10 )
		value /= 1e10;
	std::wstring digits;
	char text[40];
	const int count = sprintf( text, "%.0Lf", value );
	for( int index = 0; index < count; ++index )
		digits += btowc( text[index] );
	digits.append( exponent, btowc( '0' ) );
	// MATCH-ONLY: the conversion keeps the result in a temporary first, as the original does.
	return fn_0074f786_Iter( _Putmfld( out, international, stream, fill, negative, digits ) );
}

// MATCH-ONLY: VC6 emits the five facet members above only where they are called.
struct fn_emit_0074f786 : std::num_put<wchar_t, fn_0074f786_Iter>
{
	void emit( fn_0074f786_Iter out, std::ios_base& stream );
};

struct fn_emit_0074fc6b : std::collate<wchar_t>
{
	void emit( const wchar_t* text );
};

struct fn_emit_0074fdda : std::money_get<wchar_t, fn_0074eff0_Iter>
{
	void emit( fn_0074eff0_Iter first, std::ios_base& stream, std::ios_base::iostate& state, long double& value, std::wstring& text );
};

struct fn_emit_0074ff99 : std::money_put<wchar_t, fn_0074f786_Iter>
{
	void emit( fn_0074f786_Iter out, std::ios_base& stream, long double value );
};

#pragma inline_depth( 0 )
void fn_emit_0074f786::emit( fn_0074f786_Iter out, std::ios_base& stream )
{
	typedef std::num_put<wchar_t, fn_0074f786_Iter> OutputFacet;
	this->OutputFacet::do_put( out, stream, 0, true );
	this->OutputFacet::do_put( out, stream, 0, (const void*)0 );
}

void fn_emit_0074fc6b::emit( const wchar_t* text )
{
	typedef std::collate<wchar_t> CollateFacet;
	this->CollateFacet::do_transform( text, text );
	this->CollateFacet::do_compare( text, text, text, text );
	this->CollateFacet::do_hash( text, text );
}

// MATCH-ONLY: emits do_truename at 0x0074fbf2.
struct fn_emit_0074fbf2 : std::numpunct<wchar_t>
{
	std::wstring emit() const;
};

std::wstring fn_emit_0074fbf2::emit() const
{
	typedef std::numpunct<wchar_t> NameFacet;
	return this->NameFacet::do_truename();
}

void fn_emit_0074fdda::emit( fn_0074eff0_Iter first, std::ios_base& stream, std::ios_base::iostate& state, long double& value, std::wstring& text )
{
	typedef std::money_get<wchar_t, fn_0074eff0_Iter> MoneyFacet;
	this->MoneyFacet::do_get( first, first, false, stream, state, value );
	this->MoneyFacet::do_get( first, first, false, stream, state, text );
}

void fn_emit_0074ff99::emit( fn_0074f786_Iter out, std::ios_base& stream, long double value )
{
	typedef std::money_put<wchar_t, fn_0074f786_Iter> MoneyFacet;
	this->MoneyFacet::do_put( out, false, stream, 0, value );
}
#pragma inline_depth()

// MATCH-ONLY: the table of virtual members emits the specialization above.
template class std::messages<unsigned short>;
