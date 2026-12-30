// Unit:      unsorted/fn_0074E544.cpp
// Functions: 0x0074e544 to 0x0074eff0, 27 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

// HYPOTHESIS: the shared cleanup registered at exit, as at 0x005fbc4c.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0074e544
void fn_0074e544()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0074e550
void fn_0074e550()
{
	atexit(fn_004bd431);
}

#include <new>

// HYPOTHESIS: the guarded object at 0x00c80740 uses the bad_alloc constructor
// at 0x0074e5a7. The throw copies it through 0x0074e604.
// FUNCTION: STARFLEETOP 0x0074e55c
void fn_0074e55c()
{
	static const std::bad_alloc g_00c80740("bad allocation");
	throw g_00c80740;
}

#include <errno.h>
#include <locale>
#include <wchar.h>
#include "unsorted/fn_0074eff0_num_get.h"

// The wide string's members at 0x0046eb1e, 0x006e7fa0 and 0x0055d1cb, and truename at 0x007514cc,
// all defined in other units.
template<> void std::wstring::_Tidy( bool );
template<> std::wstring& std::wstring::append( const std::wstring&, size_type, size_type );
template<> std::wstring& std::wstring::append( size_type, wchar_t );
template<> std::wstring std::numpunct<wchar_t>::truename() const;

int fn_0074d2ae(unsigned short value);

typedef std::num_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_0074e626_NumGet;
typedef std::num_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_0074e626_NumPut;
typedef std::money_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_0074e626_MoneyGet;
typedef std::money_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_0074e626_MoneyPut;
typedef std::moneypunct<wchar_t, false> fn_0074e626_Moneypunct;
typedef std::moneypunct<wchar_t, true> fn_0074e626_MoneypunctIntl;
typedef std::time_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_0074e626_TimeGet;
typedef std::time_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > > fn_0074e626_TimePut;
typedef std::codecvt<wchar_t, char, int> fn_0074e626_Codecvt;

// MATCH-ONLY: throw() stands for the library's extern "C", after which no unwind state is kept.
_Collvec fn_00756fce() throw();

typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0074ef14_Iter;

// HYPOTHESIS: the library's _Strftime, not claimed yet, so it keeps its address.
size_t fn_0074abc1( char* out, size_t count, const char* format, const tm* time, void* names );

// The library's members and use_facet for each wide facet, defined in other units.
namespace std
{
template<> void numpunct<wchar_t>::_Init( const _Locinfo& );
template<> void messages<wchar_t>::_Init( const _Locinfo& );
template<> void time_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >::_Init( const _Locinfo& );
template<> void time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >::_Init( const _Locinfo& );
template<> fn_0074ef14_Iter& ostreambuf_iterator<wchar_t, char_traits<wchar_t> >::operator=( wchar_t );
template<> fn_0074ef14_Iter time_put<wchar_t, fn_0074ef14_Iter>::do_put( fn_0074ef14_Iter, ios_base&, const tm*, char, char ) const;
template<> fn_0074ef14_Iter num_put<wchar_t, fn_0074ef14_Iter>::do_put( fn_0074ef14_Iter, ios_base&, wchar_t, bool ) const;
template<> wstring collate<wchar_t>::do_transform( const wchar_t*, const wchar_t* ) const;
template<> fn_0074eff0_Iter money_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, bool, ios_base&, ios_base::iostate&, long double& ) const;
template<> fn_0074eff0_Iter money_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter, fn_0074eff0_Iter, bool, ios_base&, ios_base::iostate&, wstring& ) const;
template<> fn_0074ef14_Iter money_put<wchar_t, fn_0074ef14_Iter>::do_put( fn_0074ef14_Iter, bool, ios_base&, wchar_t, long double ) const;
template<> fn_0074ef14_Iter money_put<wchar_t, fn_0074ef14_Iter>::do_put( fn_0074ef14_Iter, bool, ios_base&, wchar_t, const wstring& ) const;
template<> const fn_0074e626_NumGet& use_facet( const locale&, const fn_0074e626_NumGet*, bool );
template<> const fn_0074e626_NumPut& use_facet( const locale&, const fn_0074e626_NumPut*, bool );
template<> const numpunct<wchar_t>& use_facet( const locale&, const numpunct<wchar_t>*, bool );
template<> const collate<wchar_t>& use_facet( const locale&, const collate<wchar_t>*, bool );
template<> const messages<wchar_t>& use_facet( const locale&, const messages<wchar_t>*, bool );
template<> const fn_0074e626_MoneyGet& use_facet( const locale&, const fn_0074e626_MoneyGet*, bool );
template<> const fn_0074e626_MoneyPut& use_facet( const locale&, const fn_0074e626_MoneyPut*, bool );
template<> const fn_0074e626_Moneypunct& use_facet( const locale&, const fn_0074e626_Moneypunct*, bool );
template<> const fn_0074e626_MoneypunctIntl& use_facet( const locale&, const fn_0074e626_MoneypunctIntl*, bool );
template<> const fn_0074e626_TimeGet& use_facet( const locale&, const fn_0074e626_TimeGet*, bool );
template<> const fn_0074e626_TimePut& use_facet( const locale&, const fn_0074e626_TimePut*, bool );
template<> const fn_0074e626_Codecvt& use_facet( const locale&, const fn_0074e626_Codecvt*, bool );
}

// MATCH-ONLY: the library's _Getcoll at 0x00756fce is claimed as fn_00756fce.
template<> inline void std::collate<wchar_t>::_Init( const std::_Locinfo& )
{
	_Coll = fn_00756fce();
}

// Adds one facet when its own category is asked for: a new one, or the one the source locale holds.
#define fn_0074e626_ADD( Facet ) \
	if ( ( ( ( 1 << Facet::_Getcat() ) >> 1 ) & categories ) == 0 ) \
		; \
	else if ( source == 0 ) \
		result->_Addfac( new Facet( info ), Facet::id ); \
	else \
		result->_Addfac( (facet*)&std::use_facet( *source, (const Facet*)0, true ), Facet::id )

// FUNCTION: STARFLEETOP 0x0074e626
void __cdecl std::locale::_Locimp::_Makewloc( const _Locinfo& info, category categories, _Locimp* result, const locale* source )
{
	std::_Lockit lock;
	fn_0074e626_ADD( std::ctype<wchar_t> );
	fn_0074e626_ADD( fn_0074e626_NumGet );
	fn_0074e626_ADD( fn_0074e626_NumPut );
	fn_0074e626_ADD( std::numpunct<wchar_t> );
	fn_0074e626_ADD( std::collate<wchar_t> );
	fn_0074e626_ADD( std::messages<wchar_t> );
	fn_0074e626_ADD( fn_0074e626_MoneyGet );
	fn_0074e626_ADD( fn_0074e626_MoneyPut );
	fn_0074e626_ADD( fn_0074e626_Moneypunct );
	fn_0074e626_ADD( fn_0074e626_MoneypunctIntl );
	fn_0074e626_ADD( fn_0074e626_TimeGet );
	fn_0074e626_ADD( fn_0074e626_TimePut );
	fn_0074e626_ADD( fn_0074e626_Codecvt );
}

// HYPOTHESIS: deletes the one pointer an object holds at offset zero; the class is not
// known and only unwind entries reach it.
class fn_0074eb78_Holder
{
public:
	void* m0;
	void fn_0074eb78();
};

// FUNCTION: STARFLEETOP 0x0074eb78
void fn_0074eb78_Holder::fn_0074eb78()
{
	operator delete(m0);
}

#include <limits.h>

int fn_0074d188( char* out, unsigned short value, int* state, const _Cvtvec* locale );

extern int g_0088eddc;

// HYPOTHESIS: the library's codecvt<wchar_t,char,int>::do_in, do_out and do_length, written on a
// stand-in class because the header defines them in the class. The conversion table is at +0x08.
class fn_0074ecd6_Codecvt
{
public:
	std::codecvt_base::result fn_0074eb81( int& state, const char* first, const char* last, const char*& next, unsigned short* out, unsigned short* outEnd, unsigned short*& outNext ) const;
	std::codecvt_base::result fn_0074ec03( int& state, const unsigned short* first, const unsigned short* last, const unsigned short*& next, char* out, char* outEnd, char*& outNext ) const;
	int fn_0074ecd6( int& state, const unsigned short* first, const unsigned short* last, size_t count ) const;
	char pad00[0x08];
	_Cvtvec cvt;
};

// FUNCTION: STARFLEETOP 0x0074eb81
std::codecvt_base::result fn_0074ecd6_Codecvt::fn_0074eb81( int& state, const char* first, const char* last, const char*& next, unsigned short* out, unsigned short* outEnd, unsigned short*& outNext ) const
{
	next = first;
	outNext = out;
	std::codecvt_base::result answer = next == last ? std::codecvt_base::ok : std::codecvt_base::partial;
	int length;
	while( next != last && outNext != outEnd )
		switch( length = _Mbrtowc( outNext, next, last - next, &state, &cvt ) )
		{
		case -2:
			next = last;
			return answer;
		case -1:
			return std::codecvt_base::error;
		case 0:
			length = strlen( next ) + 1;
		default:
			next += length;
			++outNext;
			answer = std::codecvt_base::ok;
		}
	return answer;
}

// FUNCTION: STARFLEETOP 0x0074ec03
std::codecvt_base::result fn_0074ecd6_Codecvt::fn_0074ec03( int& state, const unsigned short* first, const unsigned short* last, const unsigned short*& next, char* out, char* outEnd, char*& outNext ) const
{
	next = first;
	outNext = out;
	std::codecvt_base::result answer = next == last ? std::codecvt_base::ok : std::codecvt_base::partial;
	int length;
	while( next != last && outNext != outEnd )
		if( g_0088eddc <= outEnd - outNext )
			if( ( length = fn_0074d188( outNext, *next, &state, &cvt ) ) <= 0 )
				return std::codecvt_base::error;
			else
			{
				++next;
				outNext += length;
				answer = std::codecvt_base::ok;
			}
		else
		{
			char buffer[MB_LEN_MAX];
			int saved = state;
			if( ( length = fn_0074d188( buffer, *next, &state, &cvt ) ) <= 0 )
				return std::codecvt_base::error;
			else if( outEnd - outNext < length )
			{
				state = saved;
				return answer;
			}
			else
			{
				memcpy( outNext, buffer, length );
				++next;
				outNext += length;
				answer = std::codecvt_base::ok;
			}
		}
	return answer;
}

// FUNCTION: STARFLEETOP 0x0074ecd6
int fn_0074ecd6_Codecvt::fn_0074ecd6( int& state, const unsigned short* first, const unsigned short* last, size_t count ) const
{
	const unsigned short* next;
	char buffer[MB_LEN_MAX];
	int length;
	for( next = first; next != last && 0 < count; ++next, count -= length )
		if( ( length = fn_0074d188( buffer, *next, &state, &cvt ) ) <= 0 || count < length )
			break;
	return next - first;
}

// FUNCTION: STARFLEETOP 0x0074ed25
template<> bool std::ctype<unsigned short>::do_is( mask flags, unsigned short value ) const
{
	return ( _Ctype._Table[narrow( value )] & flags ) != 0;
}

// FUNCTION: STARFLEETOP 0x0074ed4c
template<> const unsigned short* std::ctype<unsigned short>::do_is( const unsigned short* first, const unsigned short* last, mask* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = _Ctype._Table[narrow( *first )];
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ed8b
template<> const unsigned short* std::ctype<unsigned short>::do_scan_is( mask flags, const unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last && !is( flags, *first ); ++first )
		;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074edb7
template<> const unsigned short* std::ctype<unsigned short>::do_scan_not( mask flags, const unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last && is( flags, *first ); ++first )
		;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ede3
template<> unsigned short std::ctype<unsigned short>::do_tolower( unsigned short value ) const
{
	return widen( _Tolower( narrow( value ), &_Ctype ) );
}

// FUNCTION: STARFLEETOP 0x0074ee14
template<> const unsigned short* std::ctype<unsigned short>::do_tolower( unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last; ++first )
		*first = _Tolower( *first, &_Ctype );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ee41
template<> unsigned short std::ctype<unsigned short>::do_toupper( unsigned short value ) const
{
	return widen( _Toupper( narrow( value ), &_Ctype ) );
}

// FUNCTION: STARFLEETOP 0x0074ee72
template<> const unsigned short* std::ctype<unsigned short>::do_toupper( unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last; ++first )
		*first = _Toupper( *first, &_Ctype );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ee9f
template<> unsigned short std::ctype<unsigned short>::do_widen(char value) const
{
	return btowc(value);
}

// FUNCTION: STARFLEETOP 0x0074eeae
template<> const char* std::ctype<unsigned short>::do_widen( const char* first, const char* last, unsigned short* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = btowc( *first );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074eedb
template<> char std::ctype<unsigned short>::do_narrow(unsigned short value, char) const
{
	return (char)fn_0074d2ae(value);
}

// FUNCTION: STARFLEETOP 0x0074eee8
template<> const unsigned short* std::ctype<unsigned short>::do_narrow( const unsigned short* first, const unsigned short* last, char, char* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = (char)fn_0074d2ae( *first );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ef14
template<> fn_0074ef14_Iter std::time_put<wchar_t, fn_0074ef14_Iter>::do_put( fn_0074ef14_Iter out, std::ios_base&, const tm* time, char conversion, char modifier ) const
{
	char format[5] = { "!%x\0" };
	size_t length;
	size_t size;
	std::string text;
	if( modifier == 0 )
		format[2] = conversion;
	else
	{
		format[2] = modifier;
		format[3] = conversion;
	}
	for( size = 16; ; size *= 2 )
	{
		text.append( size, '\0' );
		if( 0 < ( length = fn_0074abc1( text.begin(), text.size(), format, time, _Tnames._Getptr() ) ) )
			break;
	}
	for( char* next = text.begin(); 0 < --length; ++out )
		*out = btowc( *++next );
	return out;
}

// FUNCTION: STARFLEETOP 0x0074eff0
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, bool& value ) const
{
	int answer = -1;
	if( stream.flags() & std::ios_base::boolalpha )
	{
		const std::numpunct<wchar_t>& punct = std::use_facet( fn_0074eff0_getloc( stream ), (const std::numpunct<wchar_t>*)0, true );
		std::wstring names( 1, (wchar_t)0 );
		names += punct.falsename();
		names += (wchar_t)0;
		names += punct.truename();
		answer = fn_00753413( first, last, 2, names.c_str() );
	}
	else
	{
		char text[32];
		char* end;
		errno = 0;
		const unsigned long number = strtoul( text, &end, _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) ) );
		if( end != text && errno == 0 && number <= 1 )
			answer = number;
	}
	if( first == last )
		state |= std::ios_base::eofbit;
	if( answer < 0 )
		state |= std::ios_base::failbit;
	else
		value = answer != 0;
	return first;
}

// MATCH-ONLY: the table of virtual members emits the two specializations above.
template class std::ctype<unsigned short>;
