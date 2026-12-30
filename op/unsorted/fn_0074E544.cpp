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

#include <locale>
#include <wchar.h>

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

// The library's members and use_facet for each wide facet, defined in other units.
namespace std
{
template<> void numpunct<wchar_t>::_Init( const _Locinfo& );
template<> void messages<wchar_t>::_Init( const _Locinfo& );
template<> void time_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >::_Init( const _Locinfo& );
template<> void time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >::_Init( const _Locinfo& );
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

// HYPOTHESIS: the library's codecvt<wchar_t,char,int>::do_length, written on a stand-in class
// because the header defines it in the class. The conversion table is at +0x08.
class fn_0074ecd6_Codecvt
{
public:
	int fn_0074ecd6( int& state, const unsigned short* first, const unsigned short* last, size_t count ) const;
	char pad00[0x08];
	_Cvtvec cvt;
};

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

// MATCH-ONLY: the table of virtual members emits the two specializations above.
template class std::ctype<unsigned short>;
